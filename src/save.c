#include "save.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "achievements.h"

// Внешние глобальные переменные времени из lab2.c
extern int g_day;
extern int g_hour;
extern int g_minute;

int save_player(const Player *p, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        printf("Ошибка: не удалось создать файл %s\n", filename);
        return 0;
    }
    
    fprintf(f, "%s\n", p->name);
    fprintf(f, "%d %d %d %d %d %d %d %d %d %d\n", 
            p->hp, p->max_hp, p->stamina, p->max_stamina,
            p->gold, p->attack, p->defense, p->level, p->exp, p->exp_to_next);
    
    for (int i = 0; i < INV_SIZE; i++) fprintf(f, "%d ", p->inventory[i]);
    fprintf(f, "\n");
    
    for (int i = 0; i < SLOT_COUNT; i++) fprintf(f, "%d ", p->equip.item_id[i]);
    fprintf(f, "\n");
    
    for (int i = 0; i < COOK_SLOTS; i++) fprintf(f, "%d ", p->cook_box1[i]);
    fprintf(f, "\n");
    for (int i = 0; i < COOK_SLOTS; i++) fprintf(f, "%d ", p->cook_box2[i]);
    fprintf(f, "\n");
    
    // Сундук в таверне (40 слотов)
    for (int i = 0; i < CHEST_SIZE; i++) fprintf(f, "%d ", p->chest[i]);
    fprintf(f, "\n");
    
    fprintf(f, "%d %d %d %d %d %d %d %f %f\n",
            p->stats.total_steps, p->stats.trees_cut, p->stats.stones_mined,
            p->stats.monsters_killed, p->stats.max_floor_reached,
            p->stats.max_damage_dealt, p->stats.max_damage_taken,
            p->stats.min_floor_time, p->stats.total_play_time);
    
    // Сохраняем достижения
    for (int i = 0; i < g_achievement_count; i++) fprintf(f, "%d ", g_achievements[i].is_done);
    fprintf(f, "\n");
    
    // Сохраняем время игры
    fprintf(f, "%d %d %d\n", g_day, g_hour, g_minute);
    
    fclose(f);
    printf("Персонаж сохранен в %s\n", filename);
    return 1;
}

Player* load_player(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        printf("Ошибка: файл %s не найден.\n", filename);
        return NULL;
    }
    
    Player *p = (Player*)malloc(sizeof(Player));
    if (!p) { fclose(f); return NULL; }
    
    if (fscanf(f, "%31s", p->name) != 1) { free(p); fclose(f); return NULL; }
    
    fscanf(f, "%d %d %d %d %d %d %d %d %d %d",
           &p->hp, &p->max_hp, &p->stamina, &p->max_stamina,
           &p->gold, &p->attack, &p->defense, &p->level, &p->exp, &p->exp_to_next);
    
    for (int i = 0; i < INV_SIZE; i++) fscanf(f, "%d", &p->inventory[i]);
    
    for (int i = 0; i < SLOT_COUNT; i++) fscanf(f, "%d", &p->equip.item_id[i]);
    
    for (int i = 0; i < COOK_SLOTS; i++) fscanf(f, "%d", &p->cook_box1[i]);
    for (int i = 0; i < COOK_SLOTS; i++) fscanf(f, "%d", &p->cook_box2[i]);
    
    // Сундук в таверне (40 слотов)
    for (int i = 0; i < CHEST_SIZE; i++) fscanf(f, "%d", &p->chest[i]);
    
    fscanf(f, "%d %d %d %d %d %d %d %lf %lf",
           &p->stats.total_steps, &p->stats.trees_cut, &p->stats.stones_mined,
           &p->stats.monsters_killed, &p->stats.max_floor_reached,
           &p->stats.max_damage_dealt, &p->stats.max_damage_taken,
           &p->stats.min_floor_time, &p->stats.total_play_time);
    
    // Загружаем достижения
    for (int i = 0; i < g_achievement_count; i++) fscanf(f, "%d", &g_achievements[i].is_done);
    
    // Загружаем время игры
    fscanf(f, "%d %d %d", &g_day, &g_hour, &g_minute);
    
    fclose(f);
    printf("Персонаж загружен из %s\n", filename);
    return p;
}