/**
 * @file backend_object.h
 * @brief Расширенные структуры для управления состоянием игры Tetris.
 *
 * Этот файл определяет структуры Coords_t и ExtendGameInfo_t, используемые
 * для хранения координат текущей фигуры, состояния игры и синхронизации
 * потоков.
 */

#ifndef __BACKEND_OBJECT_H__
#define __BACKEND_OBJECT_H__

/**
 * @struct Coords_t
 * @brief Структура для хранения координат на игровом поле.
 *
 * @param x Координата по горизонтали.
 * @param y Координата по вертикали.
 */
typedef struct Coords_t {
  int x;
  int y;
} Coords_t;

/**
 * @struct ExtendGameInfo_t
 * @brief Расширенная структура для управления состоянием игры Tetris.
 *
 * @param game_info Указатель на базовую структуру GameInfo_t, хранящую
 * состояние игры.
 * @param coords Указатель на текущие координаты фигуры на игровом поле.
 * @param prev_coords Предыдущие координаты фигуры, для отката движения.
 * @param state Указатель на текущее состояние игры (GameState_t).
 * @param current_figure Двумерный массив текущей фигуры.
 * @param status Статус для обработки потока и очистки поля.
 * @param mtx Mutex для синхронизации доступа к структуре в многопоточном
 * режиме.
 */
typedef struct ExtendGameInfo_t {
  GameInfo_t *game_info;
  Coords_t *coords;
  Coords_t prev_coords;
  GameState_t *state;
  int **current_figure;
  int status;
  pthread_mutex_t mtx;

} ExtendGameInfo_t;

#endif