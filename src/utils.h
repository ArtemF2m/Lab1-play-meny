#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define MAX_ITEMS 35
#define MAX_NAME_LEN 32

//статы 
typedef struct {
    int total_steps;        // Всего шагов
    int trees_cut;          // Убито деревьев
    int stones_mined;       // Убито камней
    int monsters_killed;    // Убито монстров
    int max_floor_reached;  // Максимальный этаж
    int max_damage_dealt;   // Макс нанесенный урон
    int max_damage_taken;   // Макс полученный урон
    double min_floor_time;  // Рекорд скорости этажа (в секундах)
    double total_play_time; // Общее время в игре
} Stats;

int get_daily_seed(void);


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
    char name[32];
    float weight;
} ItemInfo;

extern Recipe g_recipes[100];
extern int g_recipe_count;
extern FoodEffect g_food_effects[50];
extern int g_food_count;
extern float g_item_weights[MAX_ITEMS];

void load_recipes(void);
void load_food_effects(void);
float get_item_weight(int item_id);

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
#define ITEM_TEA_BLACK 15 // +50 стамины
#define ITEM_TEA_GREEN 16 // +20 стамины, +20 хп
#define ITEM_TEA_RASPBERRY 17 // +50 хп
#define ITEM_GRASS 18
#define ITEM_BIG_BODY   19 // O
#define ITEM_SMALL_BODY 20 // 0
#define ITEM_BERRIES 21 //
#define ITEM_MEAT 22 // Мясо
#define ITEM_TEA_HERBAL     23 // Чай из трав
#define ITEM_COOKED_MEAT    24 // Жареное мясо
#define ITEM_BIG_STEAK      25 // Большой стейк
#define ITEM_MEAT_SALAD     26 // Мясо с салатом
#define ITEM_RAW_MEAT       27 // Непрожаренное мясо
#define ITEM_BITTER_SALAD   28 // Горький салат
#define ITEM_DRY_BREAD      29 // Сухой хлеб
#define ITEM_SHAURMA        30 // ЛЕГЕНДАРНАЯ ШАУРМА
#define ITEM_WILD_TEA       31 // Дикий чай
#define ITEM_DRIED_BERRIES  32 // Кустик высушенных ягод
#define ITEM_STONE_SOUP     33 // Каменный суп
#define ITEM_SLOP           34 // Бурда



#define MAX_ITEMS 35
#define MAX_NAME_LEN 32


// Символы карты
#define TOWER_WALL       '*' // Дерево
#define TOWER_FLOOR      '.'
#define TOWER_MIRROR     '|'
#define TOWER_MIRROR_H   '-'
#define TOWER_STAIR_UP   'H'//лестнеца 
#define TOWER_STAIR_DOWN 'D'//выход
#define TOWER_SWITCH     'X'//рычаг 
#define TOWER_HERO       '@'//герой собака
#define TOWER_MIRROR_HERO 'M'//монстр
#define TOWER_CRITTER 'r' //зверёк
#define TOWER_GRASS 'w' // Трава
#define TOWER_CAMPFIRE '^'//костёр 


// Символы выпавших предметов
#define DROP_LOG   'L'
#define DROP_STONE 'S'
#define DROP_GOLD  'G' //голда 50 10 1 
#define DROP_TEA   'U' // ЧАААААААААААААААААААЙ
#define DROP_BIG_BODY   'O'
#define DROP_SMALL_BODY '0'

extern char g_item_names[MAX_ITEMS][MAX_NAME_LEN];
extern char g_last_event[256];

int  read_int(int *value);
void read_line(char *buf, int size);
void load_item_names(void);
void clear_screen(void);
#endif