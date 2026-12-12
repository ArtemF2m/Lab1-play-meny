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
    for (int i = 0; i < CHEST_SIZE; i++) {  
        p->chest[i] = ITEM_EMPTY;
    }
    // Обнуляем статистику (ДО return p!)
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
        // Выводим статистику перед очисткой
        printf("\n===== Итоговая статистика =====\n");
        printf("Шагов: %d | Деревьев: %d | Камней: %d\n", 
               (*p)->stats.total_steps, (*p)->stats.trees_cut, (*p)->stats.stones_mined);
        printf("Убито монстров: %d | Макс. этаж: %d\n", 
               (*p)->stats.monsters_killed, (*p)->stats.max_floor_reached);
        printf("Макс. нанесенный урон: %d | Макс. полученный урон: %d\n", 
               (*p)->stats.max_damage_dealt, (*p)->stats.max_damage_taken);
        printf("Рекорд скорости этажа: %.0f сек.\n", (*p)->stats.min_floor_time);
        printf("Общее время в игре: %.0f сек.\n", (*p)->stats.total_play_time);
        printf("=================================\n");
        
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
        clear_screen();
        printf("\n--- Управление снаряжением ---\n");
        printf("Текущая экипировка:\n");
        const char *slot_names[] = {"Голова", "Тело", "Обувь"};
        for (int i = 0; i < SLOT_COUNT; i++) {
            printf("  %s: %s\n", slot_names[i], 
                   p->equip.item_id[i] == ITEM_EMPTY ? "Пусто" : g_item_names[p->equip.item_id[i]]);
        }
        
        printf("\nИнвентарь (экипировка):\n");
        int has_equip = 0;
        for (int i = 0; i < INV_SIZE; i++) {
            int id = p->inventory[i];
            if (id == ITEM_HELMET || id == ITEM_CHEST || id == ITEM_BOOTS) {
                printf("  [%d] %s\n", i, g_item_names[id]);
                has_equip = 1;
            }
        }
        if (!has_equip) printf("  (нет экипировки в рюкзаке)\n");
        
        printf("\n[1] Надеть предмет из рюкзака\n");
        printf("[2] Снять всё\n");
        printf("[0] Назад\n");
        printf("Выбор: ");

        if (!read_int(&choice)) continue;

        if (choice == 0) return;
        
        if (choice == 1) {
            int slot;
            printf("Какой слот из рюкзака надеть? (0-%d): ", INV_SIZE - 1);
            if (!read_int(&slot)) continue;
            if (slot < 0 || slot >= INV_SIZE || p->inventory[slot] == ITEM_EMPTY) {
                printf("Неверный слот или он пуст.\n");
                wait_enter();
                continue;
            }
            
            int item_id = p->inventory[slot];
            int hp_b, st_b;
            EquipSlot equip_slot;
            player_get_item_stats(item_id, &hp_b, &st_b, &equip_slot);
            
            if (hp_b == 0 && st_b == 0) {
                printf("Этот предмет нельзя надеть (это не экипировка).\n");
                wait_enter();
                continue;
            }
            
            // Если слот экипировки уже занят — вернём старый предмет в рюкзак
            if (p->equip.item_id[equip_slot] != ITEM_EMPTY) {
                int old_item = p->equip.item_id[equip_slot];
                int free_slot = -1;
                for (int i = 0; i < INV_SIZE; i++) {
                    if (p->inventory[i] == ITEM_EMPTY) { free_slot = i; break; }
                }
                if (free_slot == -1) {
                    printf("Рюкзак полон! Нельзя снять старую экипировку.\n");
                    wait_enter();
                    continue;
                }
                p->inventory[free_slot] = old_item;
            }
            
            // Надеваем новый предмет
            p->equip.item_id[equip_slot] = item_id;
            p->inventory[slot] = ITEM_EMPTY;
            printf("Вы надели: %s\n", g_item_names[item_id]);
            player_update_stats(p);
            wait_enter();
        } 
        else if (choice == 2) {
            // Снять всё — вернуть в рюкзак
            int all_fit = 1;
            for (int i = 0; i < SLOT_COUNT; i++) {
                if (p->equip.item_id[i] != ITEM_EMPTY) {
                    int free_slot = -1;
                    for (int j = 0; j < INV_SIZE; j++) {
                        if (p->inventory[j] == ITEM_EMPTY) { free_slot = j; break; }
                    }
                    if (free_slot == -1) { all_fit = 0; break; }
                }
            }
            if (!all_fit) {
                printf("Рюкзак полон! Нельзя снять всю экипировку.\n");
                wait_enter();
                continue;
            }
            
            for (int i = 0; i < SLOT_COUNT; i++) {
                if (p->equip.item_id[i] != ITEM_EMPTY) {
                    int item = p->equip.item_id[i];
                    for (int j = 0; j < INV_SIZE; j++) {
                        if (p->inventory[j] == ITEM_EMPTY) {
                            p->inventory[j] = item;
                            break;
                        }
                    }
                    p->equip.item_id[i] = ITEM_EMPTY;
                }
            }
            player_update_stats(p);
            printf("Вся экипировка снята.\n");
            wait_enter();
        }
    }
}

void player_print_card(const Player *p) {
    printf("\n===== Карточка персонажа =====\n");
    printf("Имя: %s\n", p->name);
    printf("Уровень: %d | Опыт: %d/%d\n", p->level, p->exp, p->exp_to_next);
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
                } else {
                    // Ищем эффект в загруженных данных
                    int found_effect = 0;
                    for (int i = 0; i < g_food_count; i++) {
                        if (g_food_effects[i].item_id == item_id) {
                            p->hp += g_food_effects[i].hp_change;
                            if (p->hp > p->max_hp) p->hp = p->max_hp;
                            if (p->hp < 0) p->hp = 0;
                            
                            p->stamina += g_food_effects[i].stamina_change;
                            if (p->stamina > p->max_stamina) p->stamina = p->max_stamina;
                            if (p->stamina < 0) p->stamina = 0;
                            
                            printf("Вы съели %s. HP: %+d, Стамина: %+d\n", 
                                   g_item_names[item_id], 
                                   g_food_effects[i].hp_change, 
                                   g_food_effects[i].stamina_change);
                            
                            p->inventory[slot] = ITEM_EMPTY;
                            found_effect = 1;
                            break;
                        }
                    }
                    if (!found_effect) {
                        printf("Этот предмет нельзя использовать напрямую.\n");
                    }
                }
            } else {
                printf("Неверный слот.\n");
            }
        }
    }
}

void player_chest_menu(Player *p) {
    int choice;
    while (1) {
        clear_screen();
        printf("\n--- СУНДУК В ТАВЕРНЕ (40 слотов) ---\n");
        printf("Золото: %d\n", p->gold);
        printf("\nСодержимое сундука:\n");
        int empty_chest = 1;
        for (int i = 0; i < CHEST_SIZE; i++) {
            if (p->chest[i] != ITEM_EMPTY) {
                printf("  [%2d] %s\n", i, g_item_names[p->chest[i]]);
                empty_chest = 0;
            }
        }
        if (empty_chest) printf("  (сундук пуст)\n");
        
        printf("\nВаш рюкзак:\n");
        int empty_inv = 1;
        for (int i = 0; i < INV_SIZE; i++) {
            if (p->inventory[i] != ITEM_EMPTY) {
                printf("  [%2d] %s\n", i, g_item_names[p->inventory[i]]);
                empty_inv = 0;
            }
        }
        if (empty_inv) printf("  (рюкзак пуст)\n");
        
        printf("\n[1] Положить предмет из рюкзака в сундук\n");
        printf("[2] Забрать предмет из сундука в рюкзак\n");
        printf("[0] Назад\n");
        printf("Выбор: ");
        
        if (!read_int(&choice)) continue;
        
        if (choice == 0) return;
        
        if (choice == 1) {
            int slot;
            printf("Какой слот рюкзака положить? (0-%d): ", INV_SIZE - 1);
            if (!read_int(&slot)) continue;
            if (slot < 0 || slot >= INV_SIZE || p->inventory[slot] == ITEM_EMPTY) {
                printf("Неверный слот или он пуст.\n");
                wait_enter();
                continue;
            }
            int free_chest = -1;
            for (int i = 0; i < CHEST_SIZE; i++) {
                if (p->chest[i] == ITEM_EMPTY) { free_chest = i; break; }
            }
            if (free_chest == -1) {
                printf("Сундук полон!\n");
                wait_enter();
                continue;
            }
            p->chest[free_chest] = p->inventory[slot];
            p->inventory[slot] = ITEM_EMPTY;
            printf("Предмет перемещён в сундук.\n");
            wait_enter();
        }
        else if (choice == 2) {
            int slot;
            printf("Какой слот сундука забрать? (0-%d): ", CHEST_SIZE - 1);
            if (!read_int(&slot)) continue;
            if (slot < 0 || slot >= CHEST_SIZE || p->chest[slot] == ITEM_EMPTY) {
                printf("Неверный слот или он пуст.\n");
                wait_enter();
                continue;
            }
            int free_inv = -1;
            for (int i = 0; i < INV_SIZE; i++) {
                if (p->inventory[i] == ITEM_EMPTY) { free_inv = i; break; }
            }
            if (free_inv == -1) {
                printf("Рюкзак полон!\n");
                wait_enter();
                continue;
            }
            p->inventory[free_inv] = p->chest[slot];
            p->chest[slot] = ITEM_EMPTY;
            printf("Предмет перемещён в рюкзак.\n");
            wait_enter();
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