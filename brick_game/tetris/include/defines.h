/**
 * @file defines.h
 * @brief Основные константы и макросы для игры Tetris.
 */

#ifndef __DEFINES_H__
#define __DEFINES_H__

/** @brief Количество строк в игровом поле */
#undef MAX_ROWS
#define MAX_ROWS 20

/** @brief Количество столбцов в игровом поле */
#undef MAX_COLUMN
#define MAX_COLUMN 10

/** @brief Размер фигуры (матрица фигуры 4x4) */
#undef FIGURE_SIZE
#define FIGURE_SIZE 4

/** @brief Количество типов фигур в игре */
#undef COUNT_FIGURE
#define COUNT_FIGURE 7

/** @brief Максимальная координата X игрового поля */
#undef MAX_WIDTH_BLOCKS
#define MAX_WIDTH_BLOCKS 12

/** @brief Максимальная координата Y игрового поля */
#undef MAX_HIGHT_BLOCKS
#define MAX_HIGHT_BLOCKS 22

/** @brief Минимальная координата X игрового поля */
#undef MIN_WIDTH_BLOCKS
#define MIN_WIDTH_BLOCKS 1

/** @brief Минимальная координата Y игрового поля */
#undef MIN_HEIGHT_BLOCKS
#define MIN_HEIGHT_BLOCKS 1

/** @brief Код клавиши ESC */
#undef ESCAPE
#define ESCAPE 27

/**
 * @brief Макрос для инициализации ncurses-экрана.
 *
 * Выполняет настройку экрана, отключает эхо, скрывает курсор,
 * включает поддержку функциональных клавиш, устанавливает режим cbreak
 * и таймаут для ввода.
 *
 * @param time Время таймаута в миллисекундах.
 */
#undef WIN_INIT
#define WIN_INIT(time)    \
  {                       \
    initscr();            \
    noecho();             \
    curs_set(0);          \
    keypad(stdscr, TRUE); \
    cbreak();             \
    timeout(time);        \
  }

#endif  // __DEFINES_H__
