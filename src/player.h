#ifndef PLAYER_H
#define PLAYER_H

#include "utils.h"

#define INV_SIZE 10
#define COOK_SLOTS 8
#define CHEST_SIZE 40 

typedef enum {
    SLOT_HEAD,
    SLOT_BODY,
    SLOT_FEET,
    SLOT_COUNT
} EquipSlot;

typedef struct {
    int item_id[SLOT_COUNT];
} Equipment;

typedef struct {
    char name[MAX_NAME_LEN];
    int hp;
    int max_hp;
    int stamina;
    int max_stamina;
    int gold;
    int x, y;
    int attack;
    int defense;
    int inventory[INV_SIZE];
    int chest[CHEST_SIZE]; 
    Equipment equip;
    int cook_box1[COOK_SLOTS];
    int cook_box2[COOK_SLOTS];
    Stats stats;
    int level;
    int exp;
    int exp_to_next;
} Player;

Player* player_create(void);
void    player_free(Player **p);
void    player_print_card(const Player *p);
void    player_update_stats(Player *p);
void    player_equip_menu(Player *p);
void    player_get_item_stats(int item_id, int *hp_bonus, int *stamina_bonus, EquipSlot *slot);
void    player_inventory_menu(Player *p);
void    player_add_exp(Player *p, int amount);
void    player_chest_menu(Player *p);   
#endif