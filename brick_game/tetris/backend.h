/**
 * @file backend.h
 * @brief Интерфейс функций бэкенда игры Tetris.
 *
 * Содержит функции для инициализации и уничтожения бэкенда,
 * обработки пользовательского ввода, управления состоянием игры
 * и работы с потоками.
 */

#ifndef __BACKEND_H__
#define __BACKEND_H__

#include <unistd.h>

#include "fsm.h"
#include "include/object.h"

typedef struct ExtendGameInfo_t ExtendGameInfo_t;

/**
 * @brief Инициализация бэкенда игры.
 *
 * Создает и возвращает структуру ExtendGameInfo_t,
 * содержащую все данные игры для управления.
 *
 * @return Указатель на инициализированную структуру ExtendGameInfo_t.
 */
ExtendGameInfo_t *init_backend(void);

/**
 * @brief Уничтожение бэкенда игры.
 *
 * Освобождает ресурсы, связанные с бэкендом.
 */
void destroy_backend(void);

/**
 * @brief Потоковая функция, отвечающая за падение фигур.
 *
 * Вызывается как отдельный поток.
 *
 * @param extend_info Указатель на данные, содержащие состояние игры.
 * @return Всегда NULL.
 */
void *falling(void *extend_info);

/**
 * @brief Обрабатывает пользовательский ввод.
 *
 * В зависимости от действия пользователя обновляет состояние игры.
 *
 * @param user_action Указатель на действие пользователя.
 * @param hold Отвечает за зажатие клавиши.
 */
void userInput(UserAction_t *user_action, int hold);

/**
 * @brief Обновляет текущее состояние игры.
 *
 * Вызывается после действий пользователя или падения фигуры.
 *
 * @return Указатель на GameInfo_t с актуальным состоянием игры.
 */
GameInfo_t *updateCurrentState(void);

/**
 * @brief Изменяет статус потока, управляющего падением фигуры.
 * @param extend_info Указатель на структуру ExtendGameInfo_t.
 */
void change_thread_status(ExtendGameInfo_t *extend_info);

/**
 * @brief Получает текущее состояние игры.
 *
 * @param extend_info Указатель на структуру ExtendGameInfo_t.
 * @return Указатель на GameState_t с текущим состоянием игры.
 */
GameState_t *get_state(ExtendGameInfo_t *extend_info);

/**
 * @brief Получает текущую информацию об игровом поле.
 *
 * @param extend_info Указатель на структуру ExtendGameInfo_t.
 * @return Указатель на GameInfo_t с актуальным состоянием игрового поля.
 */
GameInfo_t *get_game_info(ExtendGameInfo_t *extend_info);

#endif