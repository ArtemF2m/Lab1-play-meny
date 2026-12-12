#include "utils.h"
#include <time.h>

char g_item_names[MAX_ITEMS][MAX_NAME_LEN];
char g_item_symbols[MAX_ITEMS] = {0};
float g_item_weights[MAX_ITEMS] = {0};
char g_last_event[256] = "Вы вошли в башню...";

Recipe g_recipes[100];
int g_recipe_count = 0;
FoodEffect g_food_effects[50];
int g_food_count = 0;
Price g_prices[100];
int g_price_count = 0;

// ===== Ввод =====
int read_int(int *value) {
    if (scanf("%d", value) != 1) {
        while (getchar() != '\n');
        return 0;
    }
    while (getchar() != '\n'); 
    return 1;
}

void read_line(char *buf, int size) {
    if (fgets(buf, size, stdin)) {
        size_t len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\n')
            buf[len - 1] = '\0';
    }
}

void wait_enter(void) {
    printf("Нажмите Enter, чтобы продолжить...");
    char tmp[16];
    fgets(tmp, sizeof(tmp), stdin);
}

// ===== Очистка экрана =====
#ifdef _WIN32
    #include <windows.h>
#endif

void clear_screen(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// ===== Загрузка предметов =====
void load_item_names(void) {
    // Дефолтные символы
    const char *def_symbols[MAX_ITEMS] = {
        " ", "L", "S", "s", "I", "W", "F", "R", "T", "G",
        "P", "K", "H", "C", "B", "U", "U", "U", "w", "O",
        "0", "y", "m", "U", "M", "S", "A", "R", "L", "B",
        "★", "U", "y", "~", "?", "Z", "j", "I", "P", "W",
        "N", "U", "K"
    };
    for (int i = 0; i < MAX_ITEMS; i++) {
        g_item_symbols[i] = def_symbols[i][0];
    }
    
    FILE *f = fopen("data/items.txt", "r");
    if (!f) { f = fopen("items.txt", "r"); } // fallback
    if (!f) return;
    
    char line[256];
    while (fgets(line, sizeof(line), f)) {
        if (line[0] == '#' || line[0] == '\n') continue;
        
        int id;
        char name[MAX_NAME_LEN];
        float weight;
        char symbol;
        
        // Пробуем прочитать: ID Название Вес Символ
        int parsed = sscanf(line, "%d %31s %f %c", &id, name, &weight, &symbol);
        
        if (parsed >= 2) {
            if (id >= 0 && id < MAX_ITEMS) {
                strncpy(g_item_names[id], name, MAX_NAME_LEN - 1);
                g_item_names[id][MAX_NAME_LEN - 1] = '\0';
                
                if (parsed >= 3) g_item_weights[id] = weight;
                if (parsed >= 4) g_item_symbols[id] = symbol;
            }
        }
    }
    fclose(f);
}

// ===== Загрузка рецептов =====
void load_recipes(void) {
    FILE *f = fopen("data/recipes.txt", "r");
    if (!f) { printf("Внимание: recipes.txt не найден.\n"); return; }
    
    char line[256];
    while (fgets(line, sizeof(line), f)) {
        if (line[0] == '#' || line[0] == '\n') continue;
        
        int result_id;
        int ingredients[10];
        int count = 0;
        
        char *token = strtok(line, " \t\n");
        if (!token) continue;
        result_id = atoi(token);
        
        token = strtok(NULL, " \t\n");
        while (token && count < 10) {
            ingredients[count++] = atoi(token);
            token = strtok(NULL, " \t\n");
        }
        
        if (count > 0 && g_recipe_count < 100) {
            g_recipes[g_recipe_count].result_id = result_id;
            memcpy(g_recipes[g_recipe_count].ingredients, ingredients, count * sizeof(int));
            g_recipes[g_recipe_count].ing_count = count;
            g_recipe_count++;
        }
    }
    fclose(f);
    printf("Загружено рецептов: %d\n", g_recipe_count);
}

// ===== Загрузка эффектов еды =====
void load_food_effects(void) {
    FILE *f = fopen("data/food.txt", "r");
    if (!f) { printf("Внимание: food.txt не найден.\n"); return; }
    
    char line[128];
    while (fgets(line, sizeof(line), f)) {
        if (line[0] == '#' || line[0] == '\n') continue;
        
        int id, hp, stam, exp = 0;
        int parsed = sscanf(line, "%d %d %d %d", &id, &hp, &stam, &exp);
        if (parsed >= 3 && g_food_count < 50) {
            g_food_effects[g_food_count].item_id = id;
            g_food_effects[g_food_count].hp_change = hp;
            g_food_effects[g_food_count].stamina_change = stam;
            g_food_effects[g_food_count].exp_gain = (parsed >= 4) ? exp : 0;
            g_food_count++;
        }
    }
    fclose(f);
    printf("Загружено эффектов еды: %d\n", g_food_count);
}

// ===== Загрузка цен =====
void load_prices(void) {
    FILE *f = fopen("data/prices.txt", "r");
    if (!f) { printf("Внимание: prices.txt не найден.\n"); return; }
    
    char line[128];
    while (fgets(line, sizeof(line), f)) {
        if (line[0] == '#' || line[0] == '\n') continue;
        
        int id, sell, buy;
        if (sscanf(line, "%d %d %d", &id, &sell, &buy) == 3 && g_price_count < 100) {
            g_prices[g_price_count].item_id = id;
            g_prices[g_price_count].sell_price = sell;
            g_prices[g_price_count].buy_price = buy;
            g_price_count++;
        }
    }
    fclose(f);
}

// ===== Вспомогательные функции =====
float get_item_weight(int item_id) {
    if (item_id >= 0 && item_id < MAX_ITEMS) return g_item_weights[item_id];
    return 0;
}

int get_sell_price(int item_id) {
    for (int i = 0; i < g_price_count; i++)
        if (g_prices[i].item_id == item_id) return g_prices[i].sell_price;
    return 0;
}

int get_buy_price(int item_id) {
    for (int i = 0; i < g_price_count; i++)
        if (g_prices[i].item_id == item_id) return g_prices[i].buy_price;
    return 0;
}

// ===== Сид для ежедневного забега =====
int get_daily_seed(void) {
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    int year = tm->tm_year + 1900;
    int month = tm->tm_mon + 1;
    int day = tm->tm_mday;
    int seed = (year - month * day);
    if (seed < 0) seed = -seed;
    return seed;
}