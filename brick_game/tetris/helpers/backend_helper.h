/**
 * @file backend_helper.h
 * @brief Вспомогательные функции для помощи backend.c управления состоянием
 * игры Tetris.
 *
 * Содержит функции для работы с игровым полем, фигурами, коллизиями,
 * очками, инициализацией и уничтожением игровых структур.
 */

#ifndef __HELPER_H__
#define __HELPER_H__

#include <fcntl.h>
#include <poll.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include "../fsm.h"
#include "../include/defines.h"

typedef struct ExtendGameInfo_t ExtendGameInfo_t;

/**
 * @brief Получает текущее состояние игры.
 * @return Указатель на ExtendGameInfo_t с текущим состоянием игры.
 */
ExtendGameInfo_t *get_game_state(void);

/**
 * @brief Проверяет коллизию фигуры с границами или другими фигурами.
 * @param info Указатель на расширенную структуру состояния игры.
 * @param dx Смещение по X.
 * @param dy Смещение по Y.
 * @return 1, если коллизия произошла, 0 иначе.
 */
int check_collision(ExtendGameInfo_t *info, int dx, int dy);

/**
 * @brief Закрепляет текущую фигуру на игровом поле.
 * @param info Указатель на расширенную структуру состояния игры.
 */
void attach_figure(ExtendGameInfo_t *info);

/**
 * @brief Очищает текущую движущуюся фигуру с поля.
 * @param info Указатель на расширенную структуру состояния игры.
 */
void clear_moving_figure(ExtendGameInfo_t *info);

/**
 * @brief Обрабатывает коллизию фигуры.
 * @param info Указатель на расширенную структуру состояния игры.
 */
void handle_collision(ExtendGameInfo_t *info);

/**
 * @brief Копирует матрицу из src в dst.
 * @param dst Целевая матрица.
 * @param src Исходная матрица.
 * @param src_size_row Количество строк в исходной матрице.
 * @param src_size_col Количество столбцов в исходной матрице.
 */
void copy_matrix(int **dst, int **src, int src_size_row, int src_size_col);

/**
 * @brief Обновляет игровое поле после движения или изменения фигуры.
 * @param extend_info Указатель на расширенную структуру состояния игры.
 */
void update_field(ExtendGameInfo_t *extend_info);

/**
 * @brief Удаляет полностью заполненные линии и обновляет счет.
 * @param info Указатель на расширенную структуру состояния игры.
 */
void remove_full_lines(ExtendGameInfo_t *info);

/**
 * @brief Проверяет, переполнено ли игровое поле сверху.
 * @param game_info Указатель на расширенную структуру состояния игры.
 * @return 1, если есть переполнение, 0 иначе.
 */
int is_overflow(ExtendGameInfo_t *game_info);

/**
 * @brief Вращает текущую фигуру на поле.
 * @param info Указатель на расширенную структуру состояния игры.
 */
void rotate_figure(ExtendGameInfo_t *info);

/**
 * @brief Сохраняет текущий счет в файл.
 * @param extend_info Указатель на расширенную структуру состояния игры.
 */
void save_score(ExtendGameInfo_t *extend_info);

/**
 * @brief Спавнит новую фигуру на игровом поле.
 * @param extend_info Указатель на расширенную структуру состояния игры.
 */
void spawn_figure(ExtendGameInfo_t *extend_info);

/**
 * @brief Заполняет фигуру по типу.
 * @param random_type Тип фигуры.
 * @param figure Двумерный массив фигуры.
 */
void fill_figure(int random_type, int **figure);

/**
 * @brief Проверяет, что указатель не NULL.
 * @param ptr Указатель на объект.
 * @param msg_error Сообщение об ошибке в случае NULL.
 */
void check_not_null(const void *ptr, const char *msg_error);

/**
 * @brief Обрабатывает движение фигуры влево.
 * @param info Указатель на расширенную структуру состояния игры.
 */
void process_left(ExtendGameInfo_t *info);

/**
 * @brief Обрабатывает движение фигуры вправо.
 * @param info Указатель на расширенную структуру состояния игры.
 */
void process_right(ExtendGameInfo_t *info);

/**
 * @brief Обрабатывает движение фигуры вниз.
 * @param info Указатель на расширенную структуру состояния игры.
 */
void process_down(ExtendGameInfo_t *info);

/**
 * @brief Перемещает фигуру в зависимости от действия пользователя.
 * @param user_action Указатель на действие пользователя.
 * @param extend_info Указатель на расширенную структуру состояния игры.
 */
void move_figure(UserAction_t *user_action, ExtendGameInfo_t *extend_info);

/**
 * @brief Инициализирует игровое состояние.
 * @param extend_info Указатель на расширенную структуру состояния игры.
 */
void init_game_info(ExtendGameInfo_t *extend_info);

/**
 * @brief Инициализирует координаты фигуры.
 * @param extend_info Указатель на расширенную структуру состояния игры.
 */
void init_coords(ExtendGameInfo_t *extend_info);

/**
 * @brief Инициализирует состояние игры.
 * @param extend_info Указатель на расширенную структуру состояния игры.
 */
void init_state(ExtendGameInfo_t *extend_info);

/**
 * @brief Инициализирует фигуру на игровом поле.
 * @param extend_info Указатель на расширенную структуру состояния игры.
 */
void init_figure(ExtendGameInfo_t *extend_info);

/**
 * @brief Освобождает ресурсы, связанные с игровым состоянием.
 * @param extend_info Указатель на расширенную структуру состояния игры.
 */
void destroy_game_info(ExtendGameInfo_t *extend_info);

/**
 * @brief Освобождает ресурсы, связанные с координатами.
 * @param extend_info Указатель на расширенную структуру состояния игры.
 */
void destroy_coords(ExtendGameInfo_t *extend_info);

/**
 * @brief Освобождает ресурсы, связанные с игровым состоянием.
 * @param extend_info Указатель на расширенную структуру состояния игры.
 */
void destroy_state(ExtendGameInfo_t *extend_info);

/**
 * @brief Освобождает ресурсы, связанные с текущей фигурой.
 * @param extend_info Указатель на расширенную структуру состояния игры.
 */
void destroy_figure(ExtendGameInfo_t *extend_info);

#endif  // backend_helper.h