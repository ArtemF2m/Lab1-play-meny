#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "utils.h"
#include "player.h"
#include "map.h"
#include "save.h"

int g_day = 1;
int g_hour = 8;
int g_minute = 0;

void campfire_loop(Player *player, Map *m);

void time_menu(Player **p) {
    int choice;
    while (1) {
        clear_screen();
        printf("\n--- Время ---\n");
        printf("Сейчас: День %d, %02d:%02d\n", g_day, g_hour, g_minute);
        printf("[1] Посмотреть на часы\n");
        printf("[2] Ждать\n");
        printf("[3] Лечь спать\n");
        printf("[0] Назад\n");
        printf("Выбор: ");
        if (!read_int(&choice)) continue;

        if (choice == 0) break;
        
        if (choice == 1) {
            printf("Текущее время: День %d, %02d:%02d\n", g_day, g_hour, g_minute);
        } else if (choice == 2) {
            int hours;
            printf("Сколько часов ждать? ");
            if (!read_int(&hours) || hours < 1) { printf("Ошибка.\n"); continue; }
            if (g_hour + hours >= 26) { 
                printf("Нельзя ждать до 02:00 ночи! Нужно спать.\n");
            } else {
                g_hour += hours;
                if (g_hour >= 24) { g_hour -= 24; g_day++; }
                printf("Прошло %d ч. Время: День %d, %02d:%02d\n", hours, g_day, g_hour, g_minute);
            }
        } else if (choice == 3) {
            if (!*p) { printf("Сначала создайте персонажа.\n"); continue; }
            g_day++; g_hour = 8; g_minute = 0;
            (*p)->hp = (*p)->max_hp;
            (*p)->stamina = (*p)->max_stamina;
            printf("Вы поспали. Время: День %d, 08:00. HP и стамина восстановлены.\n", g_day);
        }
    }
}

void action_pickup(Map *m, Player *p) {
    for (int i = 0; i < m->drop_count; i++) {
        if (m->drops[i].is_alive && m->drops[i].x == m->hero_x && m->drops[i].y == m->hero_y) {
            int slot = -1;
            for (int j = 0; j < INV_SIZE; j++) {
                if (p->inventory[j] == ITEM_EMPTY) { slot = j; break; }
            }
            if (slot != -1) {
                p->inventory[slot] = m->drops[i].item_id;
                if (m->drops[i].item_id == ITEM_GOLD) {
                    sprintf(g_last_event, "Вы подобрали золото в рюкзак (G).");
                } else {
                    sprintf(g_last_event, "Вы подобрали: %s", g_item_names[m->drops[i].item_id]);
                }
                m->drops[i].is_alive = 0;
            } else {
                sprintf(g_last_event, "Рюкзак полон!");
            }
            return;
        }
    }
    sprintf(g_last_event, "Здесь нечего подбирать.");
}

void action_drink_tea(Player *p) {
    int found_tea = -1;
    for (int i = 0; i < INV_SIZE; i++) {
        if (p->inventory[i] == ITEM_TEA_BLACK || 
            p->inventory[i] == ITEM_TEA_GREEN || 
            p->inventory[i] == ITEM_TEA_RASPBERRY) {
            found_tea = i;
            break;
        }
    }

    if (found_tea != -1) {
        int tea_id = p->inventory[found_tea];
        p->inventory[found_tea] = ITEM_EMPTY; 

        if (tea_id == ITEM_TEA_BLACK) {
            p->stamina += 50;
            if (p->stamina > p->max_stamina) p->stamina = p->max_stamina;
            sprintf(g_last_event, "Вы выпили черный чай. +50 стамины.");
        } else if (tea_id == ITEM_TEA_GREEN) {
            p->stamina += 20;
            if (p->stamina > p->max_stamina) p->stamina = p->max_stamina;
            p->hp += 20;
            if (p->hp > p->max_hp) p->hp = p->max_hp;
            sprintf(g_last_event, "Вы выпили зеленый чай. +20 стамины, +20 HP.");
        } else if (tea_id == ITEM_TEA_RASPBERRY) {
            p->hp += 50;
            if (p->hp > p->max_hp) p->hp = p->max_hp;
            sprintf(g_last_event, "Вы выпили малиновый чай. +50 HP.");
        }
    } else {
        sprintf(g_last_event, "В рюкзаке нет святого чая!");
    }
}

void action_move(Map *m, Player *p, char dir) {
    int nx = m->hero_x, ny = m->hero_y;
    if (dir == 'W') ny--;
    if (dir == 'S') ny++;
    if (dir == 'A') nx--;
    if (dir == 'D') nx++;

    if (nx < 0 || nx >= m->width || ny < 0 || ny >= m->height) {
        sprintf(g_last_event, "Там край карты.");
        return;
    }

    int interacted = entity_interact(m->entities, m->entity_count, p, nx, ny, m->drops, &m->drop_count, m->map, m->width, m->height);

    if (!interacted) {
        int moved = map_move(m, dir);
        if (moved) {
            p->stats.total_steps++;

            float total_weight = 0.0f;
            for (int i = 0; i < INV_SIZE; i++) {
                if (p->inventory[i] != ITEM_EMPTY) {
                    total_weight += get_item_weight(p->inventory[i]);
                }
            }

            if (total_weight > 20.0f) {
                p->stamina -= 2;
                if (p->stamina < 0) p->stamina = 0;
                sprintf(g_last_event, "Перегруз! Идти тяжело (-2 стамины).");
            } else {
                p->stamina--;
                if (p->stamina < 0) p->stamina = 0;
                sprintf(g_last_event, "Вы сделали шаг.");
            }

            if (m->map[m->hero_y][m->hero_x] == TOWER_STAIR_UP) {
                if (m->floor + 1 > p->stats.max_floor_reached) {
                    p->stats.max_floor_reached = m->floor + 1;
                }
                sprintf(g_last_event, "Вы поднялись на этаж %d!", m->floor + 1);
                int reward = 10 * m->floor;
                p->gold += reward;

                int stamina_cost = (total_weight > 20.0f) ? 10 : 5;
                p->stamina -= stamina_cost;
                if (p->stamina < 0) p->stamina = 0;

                g_hour++; if (g_hour >= 24) { g_hour -= 24; g_day++; }

                int next_floor = m->floor + 1;
                map_free(&m);
                m = map_create(next_floor);
            }
        } else {
            char cell = m->map[ny][nx];
            if (cell == TOWER_WALL) {
                const char *phrases[] = {"Ой! Там стена.", "Ай! Ушибся.", "Тут непролазная чаща!"};
                sprintf(g_last_event, "%s", phrases[rand() % 3]);
            }
            else if (cell == TOWER_MIRROR || cell == TOWER_MIRROR_H) 
                sprintf(g_last_event, "Зеркало не пускает.");
        }
    }
}

void adventure_loop(Player *player, unsigned int seed) {
    srand(seed);
    Map *m = map_create(1);
    if (!m) return;
    
    int running = 1;
    int start_gold = player->gold;
    
    while (running) {
        clear_screen();
        map_print(m, player);
        printf("Время: %02d:%02d | Последнее событие: %s\n", g_hour, g_minute, g_last_event);
        printf("Управление: W/A/S/D — ход/атака, I — инвентарь, E — подобрать, U — у костра, Q — выход\n");
        
        for (int i = 0; i < m->entity_count; i++) {
            if (m->entities[i].is_alive && m->entities[i].type == ENT_CAMPFIRE) {
                printf("Костёр горит ещё %d мин.\n", m->entities[i].hp);
            }
        }
        printf("Ход: ");
        
        char buf[16];
        if (!fgets(buf, sizeof(buf), stdin)) break;
        char dir = buf[0];
        if (dir >= 'a' && dir <= 'z') dir -= 32;

        if (dir == 'Q') {
            if (m->map[m->hero_y][m->hero_x] == TOWER_STAIR_DOWN) {
                printf("Вы вернулись домой.\n");
                running = 0;
            } else {
                printf("Выход только на лестнице вниз (D).\n");
            }
            continue;
        }
        if ((buf[0] == 'i' || buf[0] == 'I') && (buf[1] == 'i' || buf[1] == 'I')) {
            clear_screen();
            printf("\n===== СЕКРЕТНАЯ ШПАРГАЛКА =====\n");
            printf("\n--- ВСЕ ПРЕДМЕТЫ (ID, Название, Вес) ---\n");
            for (int i = 0; i < MAX_ITEMS; i++) {
                if (i == ITEM_EMPTY) continue;
                printf("  [%d] %-20s вес: %.2f\n", i, g_item_names[i], get_item_weight(i));
            }
            printf("\n--- ВСЕ РЕЦЕПТЫ (по названиям) ---\n");
            for (int r = 0; r < g_recipe_count; r++) {
                printf("  %s = ", g_item_names[g_recipes[r].result_id]);
                for (int j = 0; j < g_recipes[r].ing_count; j++) {
                    printf("%s", g_item_names[g_recipes[r].ingredients[j]]);
                    if (j < g_recipes[r].ing_count - 1) printf(" + ");
                }
                printf("\n");
            }
            printf("\n--- СИМВОЛЫ НА КАРТЕ ---\n");
            printf("  @ — Вы (игрок)\n");
            printf("  * — Дерево\n");
            printf("  # — Камень\n");
            printf("  R — Валун\n");
            printf("  M — Монстр\n");
            printf("  r — Зверёк\n");
            printf("  + — Куст ягод\n");
            printf("  w — Трава\n");
            printf("  ^ — Костёр (нажмите U рядом)\n");
            printf("  X — Рычаг\n");
            printf("  | или - — Зеркальная стена\n");
            printf("  H — Лестница вверх\n");
            printf("  D — Лестница вниз\n");
            printf("========================\n\n");
            printf("Нажмите Enter, чтобы вернуться...");
            char tmp[16];
            fgets(tmp, sizeof(tmp), stdin);
            continue;
        }
        if (dir == 'I') { player_inventory_menu(player); continue; }
        if (dir == 'E') { action_pickup(m, player); continue; }
        if (dir == 'U') {
            int near_fire = 0;
            for (int i = 0; i < m->entity_count; i++) {
                if (m->entities[i].is_alive && m->entities[i].type == ENT_CAMPFIRE) {
                    int dx = abs(m->entities[i].x - m->hero_x);
                    int dy = abs(m->entities[i].y - m->hero_y);
                    if (dx <= 1 && dy <= 1 && !(dx == 0 && dy == 0)) {
                        near_fire = 1;
                        break;
                    }
                }
            }

            if (near_fire) {
                clear_screen();
                campfire_loop(player, m);
                continue;
            } else {
                action_drink_tea(player);
                continue;
            }
        }

        if (dir != 'W' && dir != 'A' && dir != 'S' && dir != 'D') {
            sprintf(g_last_event, "Неизвестная команда.");
            continue;
        }

        action_move(m, player, dir);
        
        g_minute++;
        if (g_minute >= 60) {
            g_minute = 0;
            g_hour++;
            if (g_hour >= 24) {
                g_hour = 24; 
            }
        }

        for (int i = 0; i < m->entity_count; i++) {
            if (m->entities[i].is_alive && m->entities[i].type == ENT_CAMPFIRE) {
                m->entities[i].hp--;
                if (m->entities[i].hp <= 0) {
                    m->entities[i].is_alive = 0;
                    printf("\n*** Костёр погас... Стало темно и холодно. ***\n");
                }
            }
        }

        entity_update_critters(m->entities, m->entity_count, m->map, m->width, m->height, m->hero_x, m->hero_y);

        if (g_hour == 2 && g_minute == 0) {
            printf("Наступило 02:00 ночи. Вы засыпаете прямо на ходу...\n");
            player->stamina = 0; 
        }

        if (player->hp <= 0 || player->stamina <= 0) {
            printf("Вы упали без сил! Эвакуация...\n");
            int loss = player->gold / 2;
            player->gold -= loss;
            
            FILE *f = fopen("diary.txt", "a");
            if (f) {
                fprintf(f, "--- Отчет о походе (Обморок) ---\n");
                fprintf(f, "День %d, этаж %d\n", g_day, m->floor);
                fprintf(f, "Потеряно золота: %d\n\n", loss);
                fclose(f);
            }
            
            g_day++; g_hour = 8; g_minute = 0;
            player->hp = player->max_hp;
            player->stamina = player->max_stamina;
            running = 0;

            printf("Нажмите Enter, чтобы вернуться домой...");
            char tmp[16];
            fgets(tmp, sizeof(tmp), stdin);
        }
    }
    
    if (player->hp > 0 && player->stamina > 0) {
        FILE *f = fopen("diary.txt", "a");
        if (f) {
            fprintf(f, "--- Отчет о походе ---\n");
            fprintf(f, "День %d, этаж %d\n", g_day, m->floor);
            fprintf(f, "Заработано золота: %d\n\n", player->gold - start_gold);
            fclose(f);
        }
    }
    
    if (m) map_free(&m);
}

void campfire_loop(Player *player, Map *m) {
    int running = 1;
    while (running) {
        clear_screen();
        printf("\n--- У КОСТРА ---\n");
        printf("Вы сидите у костра. Тепло и Уютно...\n");
        printf("Время: %02d:%02d\n", g_hour, g_minute);
        
        for (int i = 0; i < m->entity_count; i++) {
            if (m->entities[i].is_alive && m->entities[i].type == ENT_CAMPFIRE) {
                printf("Костёр горит ещё %d мин.\n", m->entities[i].hp);
            }
        }
        
        printf("Ваши статы: HP %d/%d | Стамина %d/%d\n", player->hp, player->max_hp, player->stamina, player->max_stamina);
        
        printf("Костёр:\n");
        printf("       \n");
        printf(" @ ^   \n");
        printf("       \n");
        printf("Управление:\n");
        printf("Управление:\n");
        printf("  [I] Инвентарь\n");
        printf("  [R] Приготовить в кастрюле\n");
        printf("  [1] Разделать тушу\n");
        printf("  [2] Открыть кастрюлю\n");
        printf("  [9] Отдохнуть (2 часа)\n");
        printf("  [10] Подкинуть дров\n");
        printf("  [Q] Назад\n");
        printf("Ход: ");

        char buf[16];
        if (!fgets(buf, sizeof(buf), stdin)) break;
        
        if (strcmp(buf, "10\n") == 0 || strcmp(buf, "10") == 0) {
            int wood_slot = -1;
            for (int i = 0; i < INV_SIZE; i++) {
                if (player->inventory[i] == ITEM_WOOD) {
                    wood_slot = i;
                    break;
                }
            }
            if (wood_slot != -1) {
                player->inventory[wood_slot] = ITEM_EMPTY; 
                for (int i = 0; i < m->entity_count; i++) {
                    if (m->entities[i].is_alive && m->entities[i].type == ENT_CAMPFIRE) {
                        m->entities[i].hp += 240;
                        printf("Вы подкинули дров! Костёр будет гореть на 4 часа дольше.\n");
                        break;
                    }
                }
            } else {
                printf("У вас нет дров (Дерева) в инвентаре!\n");
            }
            continue;
        }

        char dir = buf[0];
        if (dir >= 'a' && dir <= 'z') dir -= 32;

        if (dir == 'Q') {
            printf("Вы возвращаетесь на карту.\n");
            running = 0;
        } else if (dir == 'I') {
            player_inventory_menu(player);
        } else if (dir == '9') {
            g_minute += 120;
            while (g_minute >= 60) { g_minute -= 60; g_hour++; }
            if (g_hour >= 24) { g_hour -= 24; g_day++; }
            player->stamina += 20;
            if (player->stamina > player->max_stamina) player->stamina = player->max_stamina;
            printf("Вы отдохнули. Прошло 2 часа. Стамина +20. Время: День %d, %02d:%02d\n", g_day, g_hour, g_minute);
            
            for (int i = 0; i < m->entity_count; i++) {
                if (m->entities[i].is_alive && m->entities[i].type == ENT_CAMPFIRE) {
                    m->entities[i].hp -= 120;
                    if (m->entities[i].hp <= 0) {
                        m->entities[i].is_alive = 0;
                        printf("\n*** Костёр погас... ***\n");
                    }
                }
            }
        } else if (dir == '2') {
            int box_num;
            printf("\nКакую кастрюлю открыть?\n[1] Кастрюля 1\n[2] Кастрюля 2\n[0] Отмена\nВыбор: ");
            if (!read_int(&box_num)) continue;
            if (box_num != 1 && box_num != 2) continue;
            
            int *box = (box_num == 1) ? player->cook_box1 : player->cook_box2;
            
            while (1) {
                printf("\n--- Кастрюля %d ---\n", box_num);
                printf("Содержимое кастрюли:\n");
                for (int i = 0; i < COOK_SLOTS; i++) {
                    printf("  [%d] %s\n", i, g_item_names[box[i]]);
                }
                printf("Ваш рюкзак:\n");
                for (int i = 0; i < INV_SIZE; i++) {
                    printf("  [%d] %s\n", i, g_item_names[player->inventory[i]]);
                }
                printf("[1] Положить предмет из рюкзака\n");
                printf("[2] Забрать предмет обратно в рюкзак\n");
                printf("[0] Назад\n");
                printf("Выбор: ");
                
                int action;
                if (!read_int(&action)) continue;
                if (action == 0) break;
                
                if (action == 1) {
                    int slot;
                    printf("Какой слот в рюкзаке? (0-%d): ", INV_SIZE - 1);
                    if (!read_int(&slot)) continue;
                    if (slot < 0 || slot >= INV_SIZE || player->inventory[slot] == ITEM_EMPTY) {
                        printf("Неверный слот или он пуст.\n");
                        continue;
                    }
                    int placed = 0;
                    for (int i = 0; i < COOK_SLOTS; i++) {
                        if (box[i] == ITEM_EMPTY) {
                            box[i] = player->inventory[slot];
                            player->inventory[slot] = ITEM_EMPTY;
                            printf("Предмет перемещен в кастрюлю.\n");
                            placed = 1;
                            break;
                        }
                    }
                    if (!placed) printf("Кастрюля полна!\n");
                } 
                else if (action == 2) {
                    int slot;
                    printf("Какой слот в кастрюле? (0-%d): ", COOK_SLOTS - 1);
                    if (!read_int(&slot)) continue;
                    if (slot < 0 || slot >= COOK_SLOTS || box[slot] == ITEM_EMPTY) {
                        printf("Неверный слот или он пуст.\n");
                        continue;
                    }
                    int placed = 0;
                    for (int i = 0; i < INV_SIZE; i++) {
                        if (player->inventory[i] == ITEM_EMPTY) {
                            player->inventory[i] = box[slot];
                            box[slot] = ITEM_EMPTY;
                            printf("Предмет возвращен в рюкзак.\n");
                            placed = 1;
                            break;
                        }
                    }
                    if (!placed) printf("Рюкзак полон!\n");
                }
            }
        } else if (dir == 'R') {
            int box_num;
            printf("В какой кастрюле готовить? [1] или [2]: ");
            if (!read_int(&box_num)) continue;
            if (box_num != 1 && box_num != 2) continue;
            
            int *box = (box_num == 1) ? player->cook_box1 : player->cook_box2;
            
            int ingredients[10];
            int ing_count = 0;
            for (int i = 0; i < COOK_SLOTS; i++) {
                if (box[i] != ITEM_EMPTY) {
                    ingredients[ing_count++] = box[i];
                }
            }
            
            if (ing_count == 0) {
                printf("Кастрюля пуста! Нечего готовить.\n");
                continue;
            }
            
            int result_id = ITEM_EMPTY;
            
            for (int r = 0; r < g_recipe_count; r++) {
                if (g_recipes[r].ing_count != ing_count) continue;
                
                int matched = 1;
                int used[10] = {0};
                
                for (int i = 0; i < g_recipes[r].ing_count; i++) {
                    int found = 0;
                    for (int j = 0; j < ing_count; j++) {
                        if (!used[j] && ingredients[j] == g_recipes[r].ingredients[i]) {
                            used[j] = 1;
                            found = 1;
                            break;
                        }
                    }
                    if (!found) { matched = 0; break; }
                }
                
                if (matched) {
                    result_id = g_recipes[r].result_id;
                    break;
                }
            }
            
            if (result_id == ITEM_EMPTY) {
                result_id = ITEM_SLOP;
            }
            
            // Опыт за готовку (читаем из food.txt!)
            for (int i = 0; i < g_food_count; i++) {
                if (g_food_effects[i].item_id == result_id) {
                    if (g_food_effects[i].exp_gain > 0) {
                        player_add_exp(player, g_food_effects[i].exp_gain);
                    }
                    break;
                }
            }
            
            int slot = -1;
            for (int i = 0; i < INV_SIZE; i++) {
                if (player->inventory[i] == ITEM_EMPTY) { slot = i; break; }
            }
            if (slot != -1) {
                player->inventory[slot] = result_id;
                printf("\nВы приготовили: %s!\n", g_item_names[result_id]);
            } else {
                printf("\nВы приготовили: %s, но рюкзак полон! Блюдо пропало.\n", g_item_names[result_id]);
            }
            
            for (int i = 0; i < COOK_SLOTS; i++) {
                box[i] = ITEM_EMPTY;
            }
            
            for (int i = 0; i < m->entity_count; i++) {
                if (m->entities[i].is_alive && m->entities[i].type == ENT_CAMPFIRE) {
                    m->entities[i].hp -= 120;
                    if (m->entities[i].hp <= 0) {
                        m->entities[i].is_alive = 0;
                        printf("\n*** Костёр погас... ***\n");
                    }
                }
            }
            
            g_minute += 120;
            while (g_minute >= 60) { g_minute -= 60; g_hour++; }
            if (g_hour >= 24) { g_hour -= 24; g_day++; }
            player->stamina += 20;
            if (player->stamina > player->max_stamina) player->stamina = player->max_stamina;
            printf("Вы отдохнули. Прошло 2 часа. Стамина +20. Время: День %d, %02d:%02d\n", g_day, g_hour, g_minute);
            
        } else if (dir == '1') {
            int found_body = -1;
            int body_type = 0;
            for (int i = 0; i < INV_SIZE; i++) {
                if (player->inventory[i] == ITEM_BIG_BODY) { found_body = i; body_type = ITEM_BIG_BODY; break; }
            }
            if (found_body == -1) {
                for (int i = 0; i < INV_SIZE; i++) {
                    if (player->inventory[i] == ITEM_SMALL_BODY) { found_body = i; body_type = ITEM_SMALL_BODY; break; }
                }
            }
            if (found_body != -1) {
                int meat_amount = (body_type == ITEM_BIG_BODY) ? 3 : 1;
                player->inventory[found_body] = ITEM_EMPTY;
                int added_meat = 0;
                for (int m_idx = 0; m_idx < meat_amount; m_idx++) {
                    int slot = -1;
                    for (int i = 0; i < INV_SIZE; i++) {
                        if (player->inventory[i] == ITEM_EMPTY) { slot = i; break; }
                    }
                    if (slot != -1) {
                        player->inventory[slot] = ITEM_MEAT;
                        added_meat++;
                    } else break;
                }
                if (added_meat > 0) printf("Вы разделали %s тушу и получили %d мяса!\n", (body_type == ITEM_BIG_BODY ? "большую" : "маленькую"), added_meat);
                if (added_meat < meat_amount) printf("Рюкзак полон! Не влезло %d мяса.\n", meat_amount - added_meat);
            } else printf("У вас нет туш для разделки!\n");
        } else {
            printf("Неизвестная команда.\n");
        }
    }
}

int main(void) {
    srand((unsigned)time(NULL));
    load_item_names();
    load_recipes();
    load_food_effects();
    
    Player *player = NULL;
    int choice;

    while (1) {
        clear_screen();
        printf("\n===== Главное меню =====\n");
        
        // Всегда доступные пункты
        printf("[1] Создать / загрузить персонажа\n");
        
        // Пункты, доступные только при наличии персонажа
        if (player) {
            printf("[2] Карточка персонажа\n");
            printf("[3] Время и отдых\n");
            printf("[4] Управление снаряжением\n");
            printf("[5] Инвентарь\n");
            printf("[9] Сохранить персонажа\n");
            printf("[10] Отправиться в приключение\n");
        }
        
        printf("[0] Выход\n");
        printf("Выбор: ");

        if (!read_int(&choice)) continue;

        switch (choice) {
            case 0:
                if (player) player_free(&player);
                return 0;
                
            case 1: {
                if (player) {
                    printf("Персонаж уже существует. Пересоздать? (1 - да, 0 - нет): ");
                    int ans;
                    read_int(&ans);
                    if (!ans) break;
                    player_free(&player);
                }
                printf("Создать нового (1) или загрузить из файла (2)?\nВыбор: ");
                int create_choice;
                if (!read_int(&create_choice)) continue;
                
                if (create_choice == 1) {
                    player = player_create();
                } else if (create_choice == 2) {
                    player = load_player("save.txt");
                    if (!player) {
                        printf("Не удалось загрузить. Создайте нового персонажа.\n");
                        wait_enter();
                    }
                }
                break;
            }
                
            case 2:
                if (!player) { printf("Сначала создайте персонажа!\n"); wait_enter(); break; }
                clear_screen();
                player_print_card(player);
                wait_enter();
                break;
                
            case 3:
                if (!player) { printf("Сначала создайте персонажа!\n"); wait_enter(); break; }
                time_menu(&player);
                break;
                
            case 4:
                if (!player) { printf("Сначала создайте персонажа!\n"); wait_enter(); break; }
                player_equip_menu(player);
                break;
                
            case 5:
                if (!player) { printf("Сначала создайте персонажа!\n"); wait_enter(); break; }
                player_inventory_menu(player);
                break;
                
            case 9:
                if (!player) { printf("Сначала создайте персонажа!\n"); wait_enter(); break; }
                save_player(player, "save.txt");
                wait_enter();
                break;
                
            case 10: {
                if (!player) { printf("Сначала создайте персонажа!\n"); wait_enter(); break; }
                if (player->stamina <= 0) { printf("У вас нет сил идти в приключение!\n"); wait_enter(); break; }
                if (g_hour == 2) { printf("Сейчас 02:00 ночи, фермер должен спать!\n"); wait_enter(); break; }
                
                printf("\nВы входите в башню. Перед вами 3 двери:\n");
                printf("[1] Ежедневный забег \n");
                printf("[2] Обычная башня \n");
                printf("[3] Забег по сиду \n");
                printf("[0] Назад\n");
                printf("Выбор: ");
                
                int door_choice;
                if (!read_int(&door_choice)) continue;
                if (door_choice == 0) continue;
                
                unsigned int seed = 0;
                if (door_choice == 1) {
                    seed = get_daily_seed();
                    printf("Ежедневный забег! Сид: %u\n", seed);
                } else if (door_choice == 2) {
                    seed = (unsigned int)time(NULL);
                    printf("Обычная башня. Случайный сид: %u\n", seed);
                } else if (door_choice == 3) {
                    printf("Введите сид (число): ");
                    int tmp;
                    if (!read_int(&tmp)) continue;
                    seed = (unsigned int)tmp;
                    printf("Забег по сиду: %u\n", seed);
                } else {
                    continue;
                }
                
                adventure_loop(player, seed);
                break;
            }
            default: 
                printf("Нет такого пункта.\n");
                wait_enter();
        }
    }
    return 0;
}