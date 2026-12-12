#include "achievements.h"
#include <stdio.h>
#include <string.h>

Achievement g_achievements[20];
int g_achievement_count = 0;

void load_achievements(void) {
    FILE *f = fopen("data/achievements.txt", "r");
    if (!f) { printf("Внимание: achievements.txt не найден.\n"); return; }
    
    char line[256];
    while (fgets(line, sizeof(line), f)) {
        if (line[0] == '#' || line[0] == '\n') continue;
        int id, reward;
        char name[64], desc[128], cond[32];
        if (sscanf(line, "%d %63[^|]|%127[^|]|%31[^|]|%d", &id, name, desc, cond, &reward) == 5) {
            g_achievements[g_achievement_count].id = id;
            strncpy(g_achievements[g_achievement_count].name, name, 63);
            strncpy(g_achievements[g_achievement_count].description, desc, 127);
            strncpy(g_achievements[g_achievement_count].condition, cond, 31);
            g_achievements[g_achievement_count].reward_gold = reward;
            g_achievements[g_achievement_count].is_done = 0;
            g_achievement_count++;
        }
    }
    fclose(f);
}

void unlock_achievement(Player *p, const char *condition) {
    for (int i = 0; i < g_achievement_count; i++) {
        if (!g_achievements[i].is_done && strcmp(g_achievements[i].condition, condition) == 0) {
            g_achievements[i].is_done = 1;
            p->gold += g_achievements[i].reward_gold;
            printf("\n*** ДОСТИЖЕНИЕ: %s! +%d золота ***\n", 
                   g_achievements[i].name, g_achievements[i].reward_gold);
        }
    }
}

void check_achievements(Player *p) {
    if (p->stats.total_steps >= 100) unlock_achievement(p, "steps_100");
    if (p->stats.total_steps >= 1000) unlock_achievement(p, "steps_1000");
    if (p->stats.monsters_killed >= 1) unlock_achievement(p, "kill_1");
    if (p->stats.monsters_killed >= 10) unlock_achievement(p, "kill_10");
    if (p->stats.max_damage_dealt >= 100) unlock_achievement(p, "dmg_100");
    if (p->stats.max_damage_dealt >= 1000) unlock_achievement(p, "dmg_1000");
}