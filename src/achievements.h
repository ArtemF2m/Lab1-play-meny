#ifndef ACHIEVEMENTS_H
#define ACHIEVEMENTS_H

#include "player.h"

typedef struct {
    int id;
    char name[64];
    char description[128];
    char condition[32];
    int reward_gold;
    int is_done;
} Achievement;

extern Achievement g_achievements[20];
extern int g_achievement_count;

void load_achievements(void);
void unlock_achievement(Player *p, const char *condition);
void check_achievements(Player *p);

#endif