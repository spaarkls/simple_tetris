#ifndef __OBJECT_H__
#define __OBJECT_H__
#include <ncurses.h>

/**
 * @file object.h
 * @brief Содержит структуру для хранения информации об игровом состоянии.
 *
 * Этот файл определяет структуру GameInfo_t, которая хранит текущее состояние
 * игрового поля, следующей фигуры, а также информацию о счете, скорости игры и
 * паузе.
 */

/**
 * @struct GameInfo_t
 * @brief Структура для хранения информации об игровом процессе.
 *
 * Поля структуры:
 * @param field: указатель на двумерный массив текущего состояния игрового поля
 * @param next: указатель на двумерный массив следующей фигуры
 * @param score: текущий счет игрока
 * @param high_score: рекордный счет
 * @param speed: скорость игры
 * @param pause: флаг паузы (0 - игра идет, 1 - игра на паузе)
 */
typedef struct {
  int **field;
  int **next;
  int score;
  int high_score;
  int speed;
  int pause;
} GameInfo_t;

#endif  // __OBJECT_H__
