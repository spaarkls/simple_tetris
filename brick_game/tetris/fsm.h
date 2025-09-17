/**
 * @file fsm.h
 * @brief Обработка сигналов от пользователя
 */

#ifndef __FSM_H__
#define __FSM_H__

#include "include/defines.h"
#include "include/object.h"

/** @brief Коды клавиш */
#undef CHAR_Q
#define CHAR_Q 113

#undef CHAR_P
#define CHAR_P 112

#undef CHAR_Z
#define CHAR_Z 122

/**
 * @enum GameState_t
 * @brief Состояния игры Tetris.
 *
 * @param START Начало игры.
 * @param SPAWN Появление новой фигуры.
 * @param MOVING Движение фигуры.
 * @param SHIFTING Сдвиг фигуры.
 * @param REACH Фигура достигла нижней границы.
 * @param COLLIDE Фигура столкнулась с другой фигурой.
 * @param GAMEOVER Конец игры.
 * @param EXIT_STATE Состояние выхода из игры.
 * @param FILE_ERROR_STATE Ошибка работы с файлом.
 */
typedef enum {
  START = 0,
  SPAWN,
  MOVING,
  SHIFTING,
  REACH,
  COLLIDE,
  GAMEOVER,
  EXIT_STATE,
  FILE_ERROR_STATE,
} GameState_t;

/**
 * @enum UserAction_t
 * @brief Сигналы от пользователя.
 *
 * @param MOVE_UP Движение фигуры вверх.
 * @param MOVE_DOWN Движение фигуры вниз.
 * @param MOVE_RIGHT Движение фигуры вправо.
 * @param MOVE_LEFT Движение фигуры влево.
 * @param EXIT Выход из игры.
 * @param ROTATE Вращение фигуры.
 * @param PAUSE Пауза игры.
 * @param ESCAPE_BTN Нажата клавиша ESC.
 * @param ENTER_BTN Нажата клавиша ENTER.
 * @param NOSIG Нет сигнала или неизвестный сигнал.
 */
typedef enum {
  MOVE_UP = 0,
  MOVE_DOWN,
  MOVE_RIGHT,
  MOVE_LEFT,
  EXIT,
  ROTATE,
  PAUSE,
  ESCAPE_BTN,
  ENTER_BTN,
  NOSIG
} UserAction_t;

/**
 * @brief Получение сигнала от пользователя по вводу.
 *
 * Преобразует код нажатой клавиши в действие пользователя.
 *
 * @param user_input Код клавиши, введенной пользователем.
 * @return UserAction_t Возвращает соответствующий сигнал действия пользователя.
 */
UserAction_t get_signal(int user_input);

#endif  // __FSM_H__
