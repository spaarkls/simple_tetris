/**
 * @file frontend.c
 * @brief Реализация функций визуализации игры Tetris.
 *
 * Содержит функции для отображения игрового поля, следующей фигуры, статистики,
 * окна паузы и других элементов через библиотеку ncurses.
 */

#include "frontend.h"

#include <stdio.h>

/**
 * @brief Рисует рамку игрового поля.
 *
 * Рисует прямоугольник с угловыми символами и линиями вокруг игрового поля.
 *
 * @param top_y Верхняя граница игрового поля (координата Y).
 * @param bottom_y Нижняя граница игрового поля (координата Y).
 * @param left_x Левая граница игрового поля (координата X).
 * @param right_x Правая граница игрового поля (координата X).
 */
static void print_rectangle_game_field(int top_y, int bottom_y, int left_x,
                                       int right_x);

/**
 * @brief Рисует оверлей игры.
 *
 * Вызывает функции рисования рамки игрового поля и информационного блока,
 * чтобы создать базовую графику экрана.
 */
static void print_overlay(void);

/**
 * @brief Рисует рамку информационного блока.
 *
 * Используется для отображения статистики, следующей фигуры и других данных.
 *
 * @param top_y Верхняя граница блока (координата Y).
 * @param bottom_y Нижняя граница блока (координата Y).
 * @param left_x Левая граница блока (координата X).
 * @param right_x Правая граница блока (координата X).
 */
static void print_rectangle_info_field(int top_y, int bottom_y, int left_x,
                                       int right_x);

/**
 * @brief Рисует следующую фигуру в информационном блоке.
 *
 * Отображает фигуру, которая появится следующей на игровом поле.
 *
 * @param game_info Указатель на структуру GameInfo_t с текущим состоянием игры,
 * содержащую массив следующей фигуры.
 */
static void print_figure(GameInfo_t *game_info);

/**
 * @brief Отображает статистику игрока.
 *
 * Выводит текущий счет, рекорд и уровень игры на экран.
 *
 * @param game_info Указатель на структуру GameInfo_t с текущим состоянием игры.
 */
static void print_stats(GameInfo_t *game_info);

/**
 * @brief Рисует текущее игровое поле.
 *
 * Отображает все блоки, которые находятся на игровом поле:
 * - '#' для закрепленных блоков,
 * - '*' для движущейся фигуры,
 * - ' ' для пустых клеток.
 *
 * @param game_info Указатель на структуру GameInfo_t с текущим состоянием игры.
 */
static void print_field(GameInfo_t *game_info);

/**
 * @brief Рисует окно паузы.
 *
 * Если игра находится на паузе, выводит надпись "PAUSE" в верхней части экрана.
 * В противном случае очищает место надписи.
 *
 * @param game_info Указатель на структуру GameInfo_t с текущим состоянием игры,
 * где хранится флаг pause.
 */
static void print_pause_window(GameInfo_t *game_info);

void init_front(void) {
  WIN_INIT(1);
  print_overlay();
}

void screen_render(GameInfo_t *game_info) {
  print_figure(game_info);
  print_stats(game_info);
  print_field(game_info);
  print_pause_window(game_info);
}

void clear_hello_screen(void) {
  mvprintw(MAX_HIGHT_BLOCKS + 1, MIN_WIDTH_BLOCKS + 3, "                     ");
}

static void print_overlay(void) {
  print_rectangle_game_field(MIN_HEIGHT_BLOCKS, MAX_HIGHT_BLOCKS,
                             MIN_WIDTH_BLOCKS, MAX_WIDTH_BLOCKS);
  print_rectangle_info_field(MIN_HEIGHT_BLOCKS, MAX_HIGHT_BLOCKS,
                             MAX_WIDTH_BLOCKS + 2, MAX_WIDTH_BLOCKS + 11 + 2);
  mvprintw(MAX_HIGHT_BLOCKS + 1, MIN_WIDTH_BLOCKS + 3, "PUSH ENTER TO START");
}

static void print_rectangle_info_field(int top_y, int bottom_y, int left_x,
                                       int right_x) {
  mvaddch(top_y, left_x, ACS_ULCORNER);
  int i = left_x + 1;
  for (; i < right_x; i++) {
    mvaddch(top_y, i, ACS_HLINE);
  }
  mvaddch(top_y, right_x, ACS_URCORNER);

  for (int i = top_y + 1; i < bottom_y; i++) {
    mvaddch(i, right_x, ACS_VLINE);
  }
  mvaddch(bottom_y, right_x, ACS_LRCORNER);

  for (int i = right_x - 1; i > left_x; i--) {
    mvaddch(bottom_y, i, ACS_HLINE);
  }
  mvaddch(bottom_y, left_x, ACS_LLCORNER);

  for (int i = bottom_y - 1; i > top_y; i--) {
    mvaddch(i, left_x, ACS_VLINE);
  }
}

static void print_rectangle_game_field(int top_y, int bottom_y, int left_x,
                                       int right_x) {
  mvaddch(top_y, left_x, ACS_ULCORNER);
  int i = left_x + 1;
  for (; i < right_x; i++) {
    mvaddch(top_y, i, ACS_HLINE);
  }
  mvaddch(top_y, right_x, ACS_URCORNER);

  for (int i = top_y + 1; i < bottom_y; i++) {
    mvaddch(i, right_x, ACS_VLINE);
  }
  mvaddch(bottom_y, right_x, ACS_LRCORNER);

  for (int i = right_x - 1; i > left_x; i--) {
    mvaddch(bottom_y, i, ACS_HLINE);
  }
  mvaddch(bottom_y, left_x, ACS_LLCORNER);

  for (int i = bottom_y - 1; i > top_y; i--) {
    mvaddch(i, left_x, ACS_VLINE);
  }
}

static void print_pause_window(GameInfo_t *game_info) {
  int y = 0;
  int x = MAX_WIDTH_BLOCKS / 2 - 1;
  if (game_info->pause) {
    mvprintw(y, x, "PAUSE");
  } else {
    mvprintw(y, x, "     ");
  }
}

static void print_stats(GameInfo_t *game_info) {
  mvprintw(10, MAX_WIDTH_BLOCKS + 3, "MAX SCORE:");
  mvprintw(11, MAX_WIDTH_BLOCKS + 6, "%d", game_info->high_score);
  mvprintw(13, MAX_WIDTH_BLOCKS + 3, "SCORE:");
  mvprintw(14, MAX_WIDTH_BLOCKS + 6, "%d", game_info->score);
  mvprintw(16, MAX_WIDTH_BLOCKS + 3, "LEVEL: %d", game_info->speed);
}

static void print_figure(GameInfo_t *game_info) {
  int x = MAX_WIDTH_BLOCKS + 6;
  int y = MIN_HEIGHT_BLOCKS + 3;
  int temp_x = x;
  int temp_y = y;

  // Maybe need move in other function;
  for (int i = 0; i < FIGURE_SIZE; i++) {
    for (int j = 0; j < FIGURE_SIZE; j++) {
      mvaddch(temp_y, temp_x, ' ');
      temp_x++;
    }
    temp_x = x;
    temp_y++;
  }

  temp_x = x;
  temp_y = y;

  for (int i = 0; i < FIGURE_SIZE; i++) {
    for (int j = 0; j < FIGURE_SIZE; j++) {
      if (game_info->next[i][j]) {
        mvaddch(temp_y, temp_x, '*');
      }
      temp_x++;
    }
    temp_x = x;
    temp_y++;
  }
}

static void print_field(GameInfo_t *game_info) {
  int x = MIN_WIDTH_BLOCKS + 1;
  int y = MIN_HEIGHT_BLOCKS + 1;

  int temp_x = x;
  int temp_y = y;

  for (int i = 0; i < MAX_ROWS; i++) {
    for (int j = 0; j < MAX_COLUMN; j++) {
      if (game_info->field[i][j] == 1) {
        mvaddch(temp_y, temp_x, '#');

      } else if (game_info->field[i][j] == 2) {
        mvaddch(temp_y, temp_x, '*');

      } else {
        mvaddch(temp_y, temp_x, ' ');
      }
      temp_x++;
    }
    temp_x = x;
    temp_y++;
  }
}