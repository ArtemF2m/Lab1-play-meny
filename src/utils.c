#include "utils.h"
#include <time.h> 
char g_item_names[MAX_ITEMS][MAX_NAME_LEN];
char g_last_event[256] = "Вы вошли в башню...";

int read_int(int *value) {
    if (scanf("%d", value) != 1) {
        while (getchar() != '\n');
        return 0;
    }
    while (getchar() != '\n'); 
    return 1;
}
void wait_enter(void) {
    printf("Нажмите Enter, чтобы продолжить...");
    char tmp[16];
    fgets(tmp, sizeof(tmp), stdin);
}
void read_line(char *buf, int size) {
    if (fgets(buf, size, stdin)) {
        size_t len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\n')
            buf[len - 1] = '\0';
    }
}

char g_item_symbols[MAX_ITEMS] = {0};

void load_item_names(void) {
    const char *def_symbols[MAX_ITEMS] = {
        " ", "L", "S", "s", "I", "W", "F", "R", "T", "G",
        "P", "K", "H", "C", "B", "U", "U", "U", "w", "O",
        "0", "y", "m", "U", "M", "S", "A", "R", "L", "B",
        "★", "U", "y", "~",  "?", "Z", "j" 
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
Recipe g_recipes[100];
int g_recipe_count = 0;
FoodEffect g_food_effects[50];
int g_food_count = 0;
float g_item_weights[MAX_ITEMS] = {0};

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
        
        if (count > 0) {
            g_recipes[g_recipe_count].result_id = result_id;
            memcpy(g_recipes[g_recipe_count].ingredients, ingredients, count * sizeof(int));
            g_recipes[g_recipe_count].ing_count = count;
            g_recipe_count++;
        }
    }
    fclose(f);
    printf("Загружено рецептов: %d\n", g_recipe_count);
}

void load_food_effects(void) {
    FILE *f = fopen("data/food.txt", "r");
    if (!f) { printf("Внимание: food.txt не найден.\n"); return; }
    
    char line[128];
    while (fgets(line, sizeof(line), f)) {
        if (line[0] == '#' || line[0] == '\n') continue;
        
        int id, hp, stam, exp;
        if (sscanf(line, "%d %d %d %d", &id, &hp, &stam, &exp) >= 3) {
            g_food_effects[g_food_count].item_id = id;
            g_food_effects[g_food_count].hp_change = hp;
            g_food_effects[g_food_count].stamina_change = stam;
            g_food_effects[g_food_count].exp_gain = (sscanf(line, "%*d %*d %*d %d", &exp) == 1) ? exp : 0;
            g_food_count++;
        }
    }
    fclose(f);
}

float get_item_weight(int item_id) {
    if (item_id >= 0 && item_id < MAX_ITEMS) return g_item_weights[item_id];
    return 0;
}

int get_daily_seed(void) {
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    int year = tm->tm_year + 1900;
    int month = tm->tm_mon + 1;
    int day = tm->tm_mday;
    int seed = (year - month * day);
    //сид положительный
    if (seed < 0) seed = -seed;
    return seed;
}