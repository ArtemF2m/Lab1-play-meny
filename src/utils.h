#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ===== СНАЧАЛА ВСЕ КОНСТАНТЫ =====
#define MAX_ITEMS 43
#define MAX_NAME_LEN 32

// ID предметов
#define ITEM_EMPTY   0
#define ITEM_WOOD    1
#define ITEM_STONE   2
#define ITEM_SEEDS   3
#define ITEM_IRON    4
#define ITEM_WATER   5
#define ITEM_FOOD    6
#define ITEM_ROPE    7
#define ITEM_TORCH   8
#define ITEM_GOLD    9
#define ITEM_PICKAXE 10
#define ITEM_LEATHER 11
#define ITEM_HELMET  12 
#define ITEM_CHEST   13
#define ITEM_BOOTS   14
#define ITEM_TEA_BLACK 15
#define ITEM_TEA_GREEN 16
#define ITEM_TEA_RASPBERRY 17
#define ITEM_GRASS 18
#define ITEM_BIG_BODY   19
#define ITEM_SMALL_BODY 20
#define ITEM_BERRIES 21
#define ITEM_MEAT 22
#define ITEM_TEA_HERBAL     23
#define ITEM_COOKED_MEAT    24
#define ITEM_BIG_STEAK      25
#define ITEM_MEAT_SALAD     26
#define ITEM_RAW_MEAT       27
#define ITEM_BITTER_SALAD   28
#define ITEM_DRY_BREAD      29
#define ITEM_SHAURMA        30
#define ITEM_WILD_TEA       31
#define ITEM_DRIED_BERRIES  32
#define ITEM_STONE_SOUP     33
#define ITEM_SLOP           34
#define ITEM_ROASTED_CRITTER 35
#define ITEM_BERRY_PUREE     36
#define ITEM_IRON_INGOT      37  // Железный слиток
#define ITEM_IRON_PICKAXE    38  // Железная кирка
#define ITEM_WHITE_COAL      39  // Белый уголь
#define ITEM_NOODLES         40  // Лапша
#define ITEM_TEA_BAG         41  // Чай из пакетика
#define ITEM_LEATHER_SKIN    42  // Шкура

// Символы карты
#define TOWER_WALL       '*'
#define TOWER_FLOOR      '.'
#define TOWER_MIRROR     '|'
#define TOWER_MIRROR_H   '-'
#define TOWER_STAIR_UP   'H'
#define TOWER_STAIR_DOWN 'D'
#define TOWER_SWITCH     'X'
#define TOWER_HERO       '@'
#define TOWER_MIRROR_HERO 'M'
#define TOWER_CRITTER 'r'
#define TOWER_GRASS 'w'
#define TOWER_CAMPFIRE '^'

// Символы выпавших предметов
#define DROP_LOG   'L'
#define DROP_STONE 'S'
#define DROP_GOLD  'G'
#define DROP_TEA   'U'
#define DROP_BIG_BODY   'O'
#define DROP_SMALL_BODY '0'

// ===== ПОТОМ СТРУКТУРЫ =====
typedef struct {
    int total_steps;
    int trees_cut;
    int stones_mined;
    int monsters_killed;
    int max_floor_reached;
    int max_damage_dealt;
    int max_damage_taken;
    double min_floor_time;
    double total_play_time;
} Stats;

typedef struct {
    int result_id;
    int ingredients[10];
    int ing_count;
} Recipe;

typedef struct {
    int item_id;
    int hp_change;
    int stamina_change;
    int exp_gain;
} FoodEffect;

typedef struct {
    int item_id;
    int sell_price;
    int buy_price;
} Price;

// ===== ПОТОМ EXTERN-ПЕРЕМЕННЫЕ =====
extern char g_item_names[MAX_ITEMS][MAX_NAME_LEN];
extern char g_item_symbols[MAX_ITEMS];
extern float g_item_weights[MAX_ITEMS];
extern char g_last_event[256];

extern Recipe g_recipes[100];
extern int g_recipe_count;
extern FoodEffect g_food_effects[50];
extern int g_food_count;
extern Price g_prices[100];
extern int g_price_count;

// ===== ПОТОМ ПРОТОТИПЫ ФУНКЦИЙ =====
int  read_int(int *value);
void read_line(char *buf, int size);
void load_item_names(void);
void load_recipes(void);
void load_food_effects(void);
void load_prices(void);
float get_item_weight(int item_id);
int get_sell_price(int item_id);
int get_buy_price(int item_id);
int get_daily_seed(void);
void clear_screen(void);
void wait_enter(void);
void clear_screen(void);
void wait_enter(void);







#endif