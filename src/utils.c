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

void read_line(char *buf, int size) {
    if (fgets(buf, size, stdin)) {
        size_t len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\n')
            buf[len - 1] = '\0';
    }
}

void load_item_names(void) {
    const char *defaults[MAX_ITEMS] = {
        "Пусто", "Дерево", "Камень", "Семена", "Железо",
        "Вода", "Еда", "Веревка", "Факел", "Золото", 
        "Кирка", "Кожа", "Шлем", "Броня", "Сапоги",
        "Чай_Черный", "Чай_Зеленый", "Чай_Малиновый",
        "Трава","Большое_Тело", "Маленькое_Тело",
        "Ягоды", "Мясо",
        "Чай_из_трав", "Жареное_мясо", "Большой_стейк",
        "Мясо_с_салатом", "Непрожаренное_мясо", "Горький_салат",
        "Сухой_хлеб", "ЛЕГЕНДАРНАЯ_ШАУРМА", "Дикий_чай",
        "Кустик_сушеных_ягод", "Каменный_суп", "Бурда"
    };
    
    for (int i = 0; i < MAX_ITEMS; i++) {
        strncpy(g_item_names[i], defaults[i], MAX_NAME_LEN - 1);
        g_item_names[i][MAX_NAME_LEN - 1] = '\0';
    }
    
    FILE *f = fopen("items.txt", "r");
    if (!f) return;
    
    char line[128];
    while (fgets(line, sizeof(line), f)) {
        int id;
        char name[MAX_NAME_LEN];
        if (sscanf(line, "%d %31s", &id, name) == 2) {
            if (id >= 0 && id < MAX_ITEMS) {
                strncpy(g_item_names[id], name, MAX_NAME_LEN - 1);
                g_item_names[id][MAX_NAME_LEN - 1] = '\0';
            }
        }
    }
    fclose(f);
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