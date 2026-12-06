#include "player.h"
#include <stdio.h>

void player_get_item_stats(int item_id, int *hp_bonus, int *stamina_bonus, EquipSlot *slot) {
    *hp_bonus = 0;
    *stamina_bonus = 0;
    *slot = SLOT_HEAD;

    if (item_id == ITEM_HELMET) {
        *hp_bonus = 20;
        *slot = SLOT_HEAD;
    } else if (item_id == ITEM_CHEST) {
        *hp_bonus = 30;
        *stamina_bonus = 10;
        *slot = SLOT_BODY;
    } else if (item_id == ITEM_BOOTS) {
        *stamina_bonus = 10;
        *slot = SLOT_FEET;
    }
}

Player* player_create(void) {
    Player *p = (Player*)malloc(sizeof(Player));
    if (!p) return NULL;

    printf("Введите имя персонажа: ");
    read_line(p->name, MAX_NAME_LEN);
    if (strlen(p->name) == 0) strcpy(p->name, "Безымянный");

    p->level = 1;
    p->exp = 0;
    p->exp_to_next = 20;
    p->max_hp = 100;
    p->hp = 100;
    p->max_stamina = 50;
    p->stamina = 50;
    p->gold = 50;
    p->attack = 5;
    p->defense = 2;

    for (int i = 0; i < INV_SIZE; i++) p->inventory[i] = ITEM_EMPTY;
    p->inventory[0] = ITEM_PICKAXE; 
    p->inventory[INV_SIZE - 1] = ITEM_TEA_BLACK;

    for (int i = 0; i < SLOT_COUNT; i++) {
        p->equip.item_id[i] = ITEM_EMPTY;
    }
    for (int i = 0; i < COOK_SLOTS; i++) {
        p->cook_box1[i] = ITEM_EMPTY;
        p->cook_box2[i] = ITEM_EMPTY;
    }

    //Обнуляем
    p->stats.total_steps = 0;
    p->stats.trees_cut = 0;
    p->stats.stones_mined = 0;
    p->stats.monsters_killed = 0;
    p->stats.max_floor_reached = 0;
    p->stats.max_damage_dealt = 0;
    p->stats.max_damage_taken = 0;
    p->stats.min_floor_time = 999999.0;
    p->stats.total_play_time = 0;

    
    printf("Создан персонаж: %s (Адрес: %p)\n", p->name, (void*)p);
    return p;
}

void player_free(Player **p) {
    if (p && *p) {
        printf("Память структуры по адресу %p освобождена.\n", (void*)*p);
        free(*p);
        *p = NULL;
    }
}

void player_update_stats(Player *p) {
    p->max_hp = 100;
    p->max_stamina = 50;

    for (int i = 0; i < SLOT_COUNT; i++) {
        if (p->equip.item_id[i] != ITEM_EMPTY) {
            int hp_b, st_b;
            EquipSlot dummy;
            player_get_item_stats(p->equip.item_id[i], &hp_b, &st_b, &dummy);
            p->max_hp += hp_b;
            p->max_stamina += st_b;
        }
    }

    if (p->hp > p->max_hp) p->hp = p->max_hp;
    if (p->stamina > p->max_stamina) p->stamina = p->max_stamina;

    printf("Экипировка обновлена. HP: %d/%d, Стамина: %d/%d\n",
           p->hp, p->max_hp, p->stamina, p->max_stamina);
}

void player_equip_menu(Player *p) {
    int choice;
    while (1) {
        printf("\n--- Управление снаряжением ---\n");
        printf("[1] Надеть Шлем (ID: %d)\n", ITEM_HELMET);
        printf("[2] Надеть Броню (ID: %d)\n", ITEM_CHEST);
        printf("[3] Надеть Сапоги (ID: %d)\n", ITEM_BOOTS);
        printf("[4] Снять всё\n");
        printf("[0] Назад\n");
        printf("Выбор: ");

        if (!read_int(&choice)) continue;

        if (choice == 0) return;
        
        if (choice >= 1 && choice <= 3) {
            int item_id = (choice == 1) ? ITEM_HELMET : (choice == 2) ? ITEM_CHEST : ITEM_BOOTS;
            
            int hp_b, st_b;
            EquipSlot slot;
            player_get_item_stats(item_id, &hp_b, &st_b, &slot);
            
            p->equip.item_id[slot] = item_id;
            printf("Вы надели: %s\n", g_item_names[item_id]);
            player_update_stats(p);
        } 
        else if (choice == 4) {
            for (int i = 0; i < SLOT_COUNT; i++) {
                p->equip.item_id[i] = ITEM_EMPTY;
            }
            player_update_stats(p);
        }
    }
}

void player_print_card(const Player *p) {
    printf("\n===== Карточка персонажа =====\n");
    printf("Имя: %s\n", p->name);
    printf("HP: %d/%d | Стамина: %d/%d\n", p->hp, p->max_hp, p->stamina, p->max_stamina);
    printf("Атака: %d | Защита: %d\n", p->attack, p->defense);
    printf("Золото: %d\n", p->gold);
    printf("Инвентарь:\n");
    for (int i = 0; i < INV_SIZE; i++) {
        printf("  Слот %d: %s\n", i, g_item_names[p->inventory[i]]);
    }
    printf("Экипировка:\n");
    const char *slot_names[] = {"Голова", "Тело", "Обувь"};
    for (int i = 0; i < SLOT_COUNT; i++) {
        printf("  %s: %s\n", slot_names[i], p->equip.item_id[i] == ITEM_EMPTY ? "Пусто" : g_item_names[p->equip.item_id[i]]);
    }
    printf("Статистика:\n");
    printf("  Шагов: %d | Убито монстров: %d | Макс. этаж: %d\n", 
           p->stats.total_steps, p->stats.monsters_killed, p->stats.max_floor_reached);
    printf("===============================\n");
}

void player_inventory_menu(Player *p) {
    int choice;
    while (1) {
        printf("\n--- Инвентарь ---\n");
        for (int i = 0; i < INV_SIZE; i++) {
            printf("[%d] %s\n", i, g_item_names[p->inventory[i]]);
        }
        printf("[10] Выбросить предмет\n");
        printf("[11] Использовать предмет (съесть/выпить)\n");
        printf("[0] Назад\n");
        printf("Выбор: ");
        
        if (!read_int(&choice)) continue;
        
        if (choice == 0) return;
        
        if (choice == 10) {
            int slot;
            printf("Какой слот выбросить? (0-%d): ", INV_SIZE - 1);
            if (!read_int(&slot)) continue;
            if (slot >= 0 && slot < INV_SIZE) {
                if (p->inventory[slot] == ITEM_EMPTY) {
                    printf("Этот слот уже пуст.\n");
                } else {
                    printf("Вы выбросили: %s\n", g_item_names[p->inventory[slot]]);
                    p->inventory[slot] = ITEM_EMPTY;
                }
            } else {
                printf("Неверный слот.\n");
            }
        } 
        else if (choice == 11) {
            int slot;
            printf("Какой слот использовать? (0-%d): ", INV_SIZE - 1);
            if (!read_int(&slot)) continue;
            if (slot >= 0 && slot < INV_SIZE) {
                int item_id = p->inventory[slot];
                
                if (item_id == ITEM_EMPTY) {
                    printf("Слот пуст.\n");
                // ... (старые проверки на чай, ягоды, мясо)
                
                } else if (item_id == ITEM_TEA_HERBAL) { // Чай из трав
                    p->stamina += 20;
                    if (p->stamina > p->max_stamina) p->stamina = p->max_stamina;
                    printf("Вы выпили чай из трав. +20 стамины.\n");
                    p->inventory[slot] = ITEM_EMPTY;
                } else if (item_id == ITEM_COOKED_MEAT) { // Жареное мясо
                    p->stamina += 50;
                    if (p->stamina > p->max_stamina) p->stamina = p->max_stamina;
                    p->hp += 15;
                    if (p->hp > p->max_hp) p->hp = p->max_hp;
                    printf("Вы съели жареное мясо. +50 стамины, +15 HP.\n");
                    p->inventory[slot] = ITEM_EMPTY;
                } else if (item_id == ITEM_BIG_STEAK) { // Большой стейк
                    p->stamina += 150;
                    if (p->stamina > p->max_stamina) p->stamina = p->max_stamina;
                    p->hp += 50;
                    if (p->hp > p->max_hp) p->hp = p->max_hp;
                    printf("Вы съели большой стейк! +150 стамины, +50 HP.\n");
                    p->inventory[slot] = ITEM_EMPTY;
                } else if (item_id == ITEM_MEAT_SALAD) { // Мясо с салатом
                    p->stamina += 60;
                    if (p->stamina > p->max_stamina) p->stamina = p->max_stamina;
                    p->hp += 20;
                    if (p->hp > p->max_hp) p->hp = p->max_hp;
                    printf("Вы съели мясо с салатом. +60 стамины, +20 HP.\n");
                    p->inventory[slot] = ITEM_EMPTY;
                } else if (item_id == ITEM_RAW_MEAT) { // Непрожаренное мясо
                    p->stamina -= 10;
                    if (p->stamina < 0) p->stamina = 0;
                    p->hp -= 30;
                    printf("Вы съели непрожаренное мясо. -10 стамины, -30 HP. Фу!\n");
                    p->inventory[slot] = ITEM_EMPTY;
                } else if (item_id == ITEM_BITTER_SALAD) { // Горький салат
                    p->stamina -= 5;
                    if (p->stamina < 0) p->stamina = 0;
                    p->hp += 20;
                    if (p->hp > p->max_hp) p->hp = p->max_hp;
                    printf("Вы съели горький салат. -5 стамины, +20 HP.\n");
                    p->inventory[slot] = ITEM_EMPTY;
                } else if (item_id == ITEM_DRY_BREAD) { // Сухой хлеб
                    p->stamina += 10;
                    if (p->stamina > p->max_stamina) p->stamina = p->max_stamina;
                    p->hp += 10;
                    if (p->hp > p->max_hp) p->hp = p->max_hp;
                    printf("Вы съели сухой хлеб. +10 стамины, +10 HP.\n");
                    p->inventory[slot] = ITEM_EMPTY;
                } else if (item_id == ITEM_SHAURMA) { // Шаурма
                    p->stamina += 200;
                    if (p->stamina > p->max_stamina) p->stamina = p->max_stamina;
                    p->hp += 100;
                    if (p->hp > p->max_hp) p->hp = p->max_hp;
                    printf("ЛЕГЕНДАРНАЯ ШАУРМА! +200 стамины, +100 HP. Пальчики оближешь!\n");
                    p->inventory[slot] = ITEM_EMPTY;
                } else if (item_id == ITEM_WILD_TEA) { // Дикий чай
                    p->stamina += 50;
                    if (p->stamina > p->max_stamina) p->stamina = p->max_stamina;
                    p->hp += 50;
                    if (p->hp > p->max_hp) p->hp = p->max_hp;
                    printf("Вы выпили дикий чай. +50 стамины, +50 HP.\n");
                    p->inventory[slot] = ITEM_EMPTY;
                } else if (item_id == ITEM_DRIED_BERRIES) { // Сушеные ягоды
                    p->stamina += 40;
                    if (p->stamina > p->max_stamina) p->stamina = p->max_stamina;
                    p->hp += 20;
                    if (p->hp > p->max_hp) p->hp = p->max_hp;
                    printf("Вы съели сушеные ягоды. +40 стамины, +20 HP.\n");
                    p->inventory[slot] = ITEM_EMPTY;
                } else if (item_id == ITEM_STONE_SOUP) { // Каменный суп
                    p->stamina -= 10;
                    if (p->stamina < 0) p->stamina = 0;
                    p->hp -= 50;
                    printf("Вы выпили каменный суп. -10 стамины, -50 HP. Зачем?!\n");
                    p->inventory[slot] = ITEM_EMPTY;
                } else if (item_id == ITEM_SLOP) { // Бурда
                    p->stamina -= 1;
                    if (p->stamina < 0) p->stamina = 0;
                    p->hp -= 1;
                    printf("Вы съели бурду. -1 стамина, -1 HP. Гадость.\n");
                    p->inventory[slot] = ITEM_EMPTY;
                } else if (item_id == ITEM_MEAT) { // Сырое мясо (ИСПРАВЛЕНО)
                    p->stamina -= 1;
                    if (p->stamina < 0) p->stamina = 0;
                    p->hp -= 25;
                    printf("Вы съели сырое мясо. -1 стамина, -25 HP. Опасно!\n");
                    p->inventory[slot] = ITEM_EMPTY;
                } else {
                    printf("Этот предмет нельзя использовать напрямую.\n");
                }
            } else {
                printf("Неверный слот.\n");
            }
        }
    }
}
void player_add_exp(Player *p, int amount) {
    p->exp += amount;
    printf("Получено %d опыта (Всего: %d/%d)\n", amount, p->exp, p->exp_to_next);
    
    while (p->exp >= p->exp_to_next) {
        p->exp -= p->exp_to_next;
        p->level++;
        p->exp_to_next = p->level * 20;
        if (p->max_hp < 400) {
            p->max_hp += 5;
            if (p->max_hp > 400) p->max_hp = 400;
        }
        if (p->max_stamina < 400) {
            p->max_stamina += 10;
            if (p->max_stamina > 400) p->max_stamina = 400;
        }
        p->hp = p->max_hp;
        p->stamina = p->max_stamina;
        
        printf("\n*** НОВЫЙ УРОВЕНЬ: %d! ***\n", p->level);
        printf("+5 HP (макс 400), +10 Стамины (макс 400). Здоровье восстановлено!\n");
    }
}