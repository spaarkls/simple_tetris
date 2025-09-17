/**
 * @file frontend.h
 * @brief Функции для визуализации игры Tetris через ncurses.
 */

#ifndef __FRONTEND_H__
#define __FRONTEND_H__

#include "../../brick_game/tetris/include/defines.h"
#include "../../brick_game/tetris/include/object.h"

/**
 * @brief Инициализация фронтенда игры.
 * Подготавливает экран и рисует основной оверлей.
 */
void init_front();

/**
 * @brief Обновление экрана игры.
 * Рисует игровое поле, следующую фигуру, статистику и окно паузы.
 *
 * @param game_info Указатель на структуру GameInfo_t с текущим состоянием игры.
 */
void screen_render(GameInfo_t *game_info);

/**
 * @brief Очищает экран приветствия.
 *
 * Удаляет сообщение "PUSH ENTER TO START" с экрана.
 */
void clear_hello_screen(void);

#endif  // frontend.h