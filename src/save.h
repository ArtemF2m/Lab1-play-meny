#ifndef SAVE_H
#define SAVE_H

#include "player.h"

// Сохранить персонажа в файл
int save_player(const Player *p, const char *filename);

// Загрузить персонажа из файла
Player* load_player(const char *filename);

#endif