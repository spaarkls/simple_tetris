/**
 * @file test.c
 * @brief Тесты для библиотеки реализующей управление игры тетрис
 */

#include <check.h>
#include <stdio.h>
#include <stdlib.h>

#include "../backend.h"
#include "../fsm.h"
#include "../helpers/backend_helper.h"
#include "../helpers/backend_object.h"

/*
    INIT GAME INFO TEST
*/

START_TEST(test_init_game_info_1) {
  ExtendGameInfo_t *extend_info = get_game_state();
  ck_assert_ptr_ne(extend_info, NULL);
  extend_info->game_info = NULL;
  init_game_info(extend_info);

  ck_assert_ptr_ne(extend_info->game_info->field, NULL);
  ck_assert_ptr_ne(extend_info->game_info->next, NULL);
  ck_assert_int_eq(extend_info->game_info->speed, 1);
  destroy_game_info(extend_info);
}
END_TEST

START_TEST(test_init_game_info_2) { init_game_info(NULL); }
END_TEST

/*
    INIT COORDS TEST
*/

START_TEST(test_init_coords_1) {
  ExtendGameInfo_t *extend_info = get_game_state();
  init_coords(extend_info);
  ck_assert_ptr_ne(extend_info->coords, NULL);
  ck_assert_int_eq(extend_info->coords->x, MAX_WIDTH_BLOCKS / 2 + 1);
  ck_assert_int_eq(extend_info->coords->y, 0);
  ck_assert_int_eq(extend_info->prev_coords.x, MAX_WIDTH_BLOCKS / 2 + 1);
  ck_assert_int_eq(extend_info->prev_coords.y, 0);
  destroy_coords(extend_info);
}
END_TEST

/*
    INIT STATE TEST
*/

START_TEST(test_init_state_1) {
  ExtendGameInfo_t *extend_info = get_game_state();
  init_state(extend_info);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_int_eq(*extend_info->state, START);
  destroy_state(extend_info);
}
END_TEST

/*
    INIT FIGURE STATE
*/

START_TEST(test_init_figure_1) {
  ExtendGameInfo_t *extend_info = get_game_state();
  init_game_info(extend_info);
  init_figure(extend_info);
  ck_assert_ptr_ne(extend_info->current_figure, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info->next, NULL);
  destroy_figure(extend_info);
  destroy_game_info(extend_info);
}
END_TEST

/*
    PROCESS LEFT TEST
*/

START_TEST(test_process_left_1) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);
  extend_info->coords->x = 1;
  process_left(extend_info);
  ck_assert_int_eq(extend_info->coords->x, 0);
  ck_assert_int_eq(*extend_info->state, MOVING);
  destroy_backend();
}
END_TEST

/*
    PROCESS RIGHT TEST
*/

START_TEST(test_process_right_1) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);
  extend_info->coords->x = 0;
  process_right(extend_info);
  ck_assert_int_eq(extend_info->coords->x, 1);
  ck_assert_int_eq(*extend_info->state, MOVING);
  destroy_backend();
}
END_TEST

/**
    PROCESS DOWN TEST
 */
START_TEST(test_process_down_1) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);
  extend_info->coords->y = 0;
  process_down(extend_info);
  ck_assert_int_eq(extend_info->coords->y, 1);
  ck_assert_int_eq(*extend_info->state, MOVING);
  destroy_backend();
}
END_TEST

START_TEST(test_process_down_2) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);

  spawn_figure(extend_info);

  extend_info->game_info->field[9][1] = 1;
  extend_info->game_info->field[9][2] = 1;
  extend_info->game_info->field[9][3] = 1;
  extend_info->game_info->field[9][4] = 1;
  extend_info->game_info->field[9][5] = 1;
  extend_info->game_info->field[9][6] = 1;

  extend_info->coords->x = 5;
  extend_info->coords->y = 19;
  process_down(extend_info);
  ck_assert_int_eq(*extend_info->state, COLLIDE);
  destroy_backend();
}
END_TEST

/*
    MOVE FIGURE TEST
*/

START_TEST(test_move_figure_1) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);

  UserAction_t user_action = MOVE_DOWN;
  move_figure(&user_action, extend_info);
  destroy_backend();
}
END_TEST

START_TEST(test_move_figure_2) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);
  UserAction_t user_action = MOVE_LEFT;
  move_figure(&user_action, extend_info);
  destroy_backend();
}
END_TEST

START_TEST(test_move_figure_3) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);
  UserAction_t user_action = MOVE_RIGHT;
  move_figure(&user_action, extend_info);
  destroy_backend();
}
END_TEST

START_TEST(test_move_figure_4) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);
  UserAction_t user_action = NOSIG;
  move_figure(&user_action, extend_info);
  destroy_backend();
}
END_TEST

/*
    SPAWN FIGURE TEST
*/

START_TEST(test_spawn_figure_1) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);
  extend_info->coords->y = 19;
  spawn_figure(extend_info);
  ck_assert_int_eq(extend_info->coords->y, 0);

  destroy_backend();
}
END_TEST

/*
    FILL FIGURE TEST
*/
START_TEST(test_fill_figure_1) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);

  fill_figure(0, extend_info->game_info->next);
  ck_assert_int_eq(extend_info->game_info->next[0][0], 2);
  ck_assert_int_eq(extend_info->game_info->next[0][1], 2);
  ck_assert_int_eq(extend_info->game_info->next[0][2], 2);
  ck_assert_int_eq(extend_info->game_info->next[0][3], 2);

  destroy_backend();
}
END_TEST

START_TEST(test_fill_figure_2) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);

  fill_figure(1, extend_info->game_info->next);
  ck_assert_int_eq(extend_info->game_info->next[0][0], 2);
  ck_assert_int_eq(extend_info->game_info->next[1][0], 2);
  ck_assert_int_eq(extend_info->game_info->next[1][1], 2);
  ck_assert_int_eq(extend_info->game_info->next[1][2], 2);

  destroy_backend();
}
END_TEST

START_TEST(test_fill_figure_3) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);

  fill_figure(2, extend_info->game_info->next);
  ck_assert_int_eq(extend_info->game_info->next[0][2], 2);
  ck_assert_int_eq(extend_info->game_info->next[1][0], 2);
  ck_assert_int_eq(extend_info->game_info->next[1][1], 2);
  ck_assert_int_eq(extend_info->game_info->next[1][2], 2);

  destroy_backend();
}
END_TEST

START_TEST(test_fill_figure_4) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);

  fill_figure(3, extend_info->game_info->next);
  ck_assert_int_eq(extend_info->game_info->next[0][0], 2);
  ck_assert_int_eq(extend_info->game_info->next[0][1], 2);
  ck_assert_int_eq(extend_info->game_info->next[1][0], 2);
  ck_assert_int_eq(extend_info->game_info->next[1][1], 2);

  destroy_backend();
}
END_TEST

START_TEST(test_fill_figure_5) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);

  fill_figure(4, extend_info->game_info->next);
  ck_assert_int_eq(extend_info->game_info->next[0][1], 2);
  ck_assert_int_eq(extend_info->game_info->next[0][2], 2);
  ck_assert_int_eq(extend_info->game_info->next[1][0], 2);
  ck_assert_int_eq(extend_info->game_info->next[1][1], 2);

  destroy_backend();
}
END_TEST

START_TEST(test_fill_figure_6) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);

  fill_figure(5, extend_info->game_info->next);
  ck_assert_int_eq(extend_info->game_info->next[0][1], 2);
  ck_assert_int_eq(extend_info->game_info->next[1][0], 2);
  ck_assert_int_eq(extend_info->game_info->next[1][1], 2);
  ck_assert_int_eq(extend_info->game_info->next[1][2], 2);

  destroy_backend();
}
END_TEST

START_TEST(test_fill_figure_7) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);

  fill_figure(6, extend_info->game_info->next);
  ck_assert_int_eq(extend_info->game_info->next[0][0], 2);
  ck_assert_int_eq(extend_info->game_info->next[0][1], 2);
  ck_assert_int_eq(extend_info->game_info->next[1][1], 2);
  ck_assert_int_eq(extend_info->game_info->next[1][2], 2);

  destroy_backend();
}
END_TEST

START_TEST(test_fill_figure_8) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);
  fill_figure(7, extend_info->game_info->next);

  for (int i = 0; i < FIGURE_SIZE; i++) {
    for (int j = 0; j < FIGURE_SIZE; j++) {
      ck_assert_int_eq(extend_info->game_info->next[i][j], 0);
    }
  }

  destroy_backend();
}
END_TEST

/*
    CHECK NOT NULL TEST
*/

START_TEST(test_check_not_null_1) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);
  check_not_null(extend_info, "test_extend_info");
  destroy_backend();
}
END_TEST

/*
    COPY MATRIX TEST
*/

START_TEST(test_copy_matrix_1) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);

  for (int i = 0; i < FIGURE_SIZE; i++) {
    for (int j = 0; j < FIGURE_SIZE; j++) {
      extend_info->game_info->next[i][j] = i + j;
    }
  }

  copy_matrix(extend_info->current_figure, extend_info->game_info->next,
              FIGURE_SIZE, FIGURE_SIZE);

  for (int i = 0; i < FIGURE_SIZE; i++) {
    for (int j = 0; j < FIGURE_SIZE; j++) {
      ck_assert_int_eq(extend_info->game_info->next[i][j],
                       extend_info->current_figure[i][j]);
    }
  }

  destroy_backend();
}

/*
    UPDATE FIELD TEST
*/

START_TEST(test_update_field_1) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);
  spawn_figure(extend_info);
  process_down(extend_info);
  update_field(extend_info);

  destroy_backend();
}
END_TEST

START_TEST(test_update_field_2) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);
  spawn_figure(extend_info);
  extend_info->status = 2;
  update_field(extend_info);

  destroy_backend();
}
END_TEST

/*
    UPDATE CURRENT STATE TEST
*/

START_TEST(test_update_current_state_1) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);

  GameInfo_t *game_info = updateCurrentState();

  ck_assert_ptr_ne(game_info, NULL);

  destroy_backend();
}
END_TEST

/*
    IS OVERFLOW TEST
*/

START_TEST(test_is_overflow_1) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);

  extend_info->game_info->field[0][0] = 1;
  extend_info->game_info->field[0][1] = 1;
  extend_info->game_info->field[0][2] = 1;
  extend_info->game_info->field[0][3] = 1;
  extend_info->game_info->field[0][4] = 1;
  extend_info->game_info->field[0][5] = 1;

  int res = is_overflow(extend_info);
  ck_assert_int_eq(res, 1);
  ck_assert_int_eq(*extend_info->state, GAMEOVER);

  destroy_backend();
}
END_TEST

START_TEST(test_is_overflow_2) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);

  int res = is_overflow(extend_info);
  ck_assert_int_eq(res, 0);

  destroy_backend();
}
END_TEST

/*
    ATTACH FIGURE TEST
*/

START_TEST(test_attach_figure_1) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);

  attach_figure(extend_info);
  destroy_backend();
}
END_TEST

/*
    REMOVE FULL LINE TEST
*/

START_TEST(test_remove_full_line_1) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);

  spawn_figure(extend_info);
  extend_info->game_info->field[19][0] = 1;
  extend_info->game_info->field[19][1] = 1;
  extend_info->game_info->field[19][2] = 1;
  extend_info->game_info->field[19][3] = 1;
  extend_info->game_info->field[19][4] = 1;
  extend_info->game_info->field[19][5] = 1;
  extend_info->game_info->field[19][6] = 1;
  extend_info->game_info->field[19][7] = 1;
  extend_info->game_info->field[19][8] = 1;
  extend_info->game_info->field[19][9] = 1;

  remove_full_lines(extend_info);
  ck_assert_int_eq(extend_info->game_info->score, 100);
  destroy_backend();
}
END_TEST

START_TEST(test_remove_full_line_2) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);

  spawn_figure(extend_info);

  for (int i = MAX_ROWS - 3; i < MAX_ROWS; i++) {
    for (int j = 0; j < MAX_COLUMN; j++) {
      extend_info->game_info->field[i][j] = 1;
    }
  }
  remove_full_lines(extend_info);
  ck_assert_int_eq(extend_info->game_info->score, 700);
  destroy_backend();
}
END_TEST

START_TEST(test_remove_full_line_3) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);

  spawn_figure(extend_info);

  for (int i = MAX_ROWS - 2; i < MAX_ROWS; i++) {
    for (int j = 0; j < MAX_COLUMN; j++) {
      extend_info->game_info->field[i][j] = 1;
    }
  }
  remove_full_lines(extend_info);
  ck_assert_int_eq(extend_info->game_info->score, 300);
  destroy_backend();
}
END_TEST

START_TEST(test_remove_full_line_4) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);

  spawn_figure(extend_info);

  for (int i = MAX_ROWS - 4; i < MAX_ROWS; i++) {
    for (int j = 0; j < MAX_COLUMN; j++) {
      extend_info->game_info->field[i][j] = 1;
    }
  }
  remove_full_lines(extend_info);
  ck_assert_int_eq(extend_info->game_info->score, 1500);
  destroy_backend();
}
END_TEST

/*
    ROTATE FIGURE TEST
*/

START_TEST(test_rotate_figure_1) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);

  spawn_figure(extend_info);
  rotate_figure(extend_info);

  destroy_backend();
}
END_TEST

/*
    SAVE SCORE TEST
*/

START_TEST(test_save_score_1) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);

  save_score(extend_info);

  destroy_backend();
}
END_TEST

START_TEST(test_save_score_2) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);

  *extend_info->state = GAMEOVER;

  save_score(extend_info);
  destroy_backend();
}
END_TEST

START_TEST(test_save_score_3) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);

  *extend_info->state = GAMEOVER;
  extend_info->game_info->score = 10000;
  save_score(extend_info);
  destroy_backend();
}
END_TEST

/*
    HANDLE COLLISION TEST
*/

START_TEST(test_handle_collision_1) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);

  handle_collision(extend_info);

  destroy_backend();
}
END_TEST

START_TEST(test_handle_collision_2) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);

  extend_info->game_info->field[0][0] = 1;
  extend_info->game_info->field[0][1] = 1;
  extend_info->game_info->field[0][2] = 1;
  extend_info->game_info->field[0][3] = 1;

  handle_collision(extend_info);

  destroy_backend();
}
END_TEST

/*
    CHANGE THREAD STATUS TEST
*/

START_TEST(test_change_thread_status_1) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);

  change_thread_status(extend_info);
  ck_assert_int_eq(extend_info->status, 0);
  change_thread_status(extend_info);

  destroy_backend();
}
END_TEST

/*
    GET GAME INFO TEST
*/

START_TEST(test_get_game_info_1) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);

  GameInfo_t *game_info = get_game_info(extend_info);
  ck_assert_ptr_ne(game_info, NULL);

  destroy_backend();
}
END_TEST

/*
    GET GAME STATE TEST
*/

START_TEST(test_get_state_1) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);

  GameState_t *state = get_state(extend_info);
  ck_assert_ptr_ne(state, NULL);

  destroy_backend();
}
END_TEST

/*
    FALLING TEST
*/

START_TEST(test_falling_1) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);

  pthread_t t;
  *extend_info->state = MOVING;
  extend_info->game_info->pause = 0;
  extend_info->game_info->speed = 10;
  pthread_create(&t, NULL, falling, extend_info);
  for (int i = 0; i < 300000000; i++);

  change_thread_status(extend_info);
  pthread_join(t, NULL);

  destroy_backend();
}
END_TEST

/*
    GET SIGNAL TEST
*/

START_TEST(test_get_signal_1) {
  int ch = 0403;
  UserAction_t ua = get_signal(ch);

  ck_assert_int_eq(ua, MOVE_UP);
}
END_TEST

START_TEST(test_get_signal_2) {
  int ch = 0402;
  UserAction_t ua = get_signal(ch);
  ck_assert_int_eq(ua, MOVE_DOWN);
}
END_TEST

START_TEST(test_get_signal_3) {
  int ch = 0404;
  UserAction_t ua = get_signal(ch);
  ck_assert_int_eq(ua, MOVE_LEFT);
}
END_TEST

START_TEST(test_get_signal_4) {
  int ch = 0405;
  UserAction_t ua = get_signal(ch);
  ck_assert_int_eq(ua, MOVE_RIGHT);
}
END_TEST

START_TEST(test_get_signal_5) {
  int ch = 113;
  UserAction_t ua = get_signal(ch);
  ck_assert_int_eq(ua, EXIT);
}
END_TEST

START_TEST(test_get_signal_6) {
  int ch = 27;
  UserAction_t ua = get_signal(ch);
  ck_assert_int_eq(ua, ESCAPE_BTN);
}
END_TEST

START_TEST(test_get_signal_7) {
  int ch = 10;
  UserAction_t ua = get_signal(ch);
  ck_assert_int_eq(ua, ENTER_BTN);
}
END_TEST

START_TEST(test_get_signal_8) {
  int ch = 122;
  UserAction_t ua = get_signal(ch);
  ck_assert_int_eq(ua, ROTATE);
}
END_TEST

START_TEST(test_get_signal_9) {
  int ch = 112;
  UserAction_t ua = get_signal(ch);
  ck_assert_int_eq(ua, PAUSE);
}
END_TEST

START_TEST(test_get_signal_10) {
  int ch = 88;
  UserAction_t ua = get_signal(ch);
  ck_assert_int_eq(ua, NOSIG);
}
END_TEST

/*
    USER INPUT TEST
*/

START_TEST(test_user_input_1) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);

  UserAction_t ua = EXIT;
  *extend_info->state = START;
  userInput(&ua, 0);
  ck_assert_int_eq(*extend_info->state, EXIT_STATE);

  destroy_backend();
}
END_TEST

START_TEST(test_user_input_2) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);

  UserAction_t ua = PAUSE;
  userInput(&ua, 0);
  ck_assert_int_eq(extend_info->game_info->pause, 1);

  destroy_backend();
}
END_TEST

START_TEST(test_user_input_3) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);
  extend_info->game_info->pause = 1;
  UserAction_t ua = PAUSE;
  userInput(&ua, 0);
  ck_assert_int_eq(extend_info->game_info->pause, 0);

  destroy_backend();
}
END_TEST

START_TEST(test_user_input_4) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);
  UserAction_t ua = ROTATE;

  userInput(&ua, 0);
  ck_assert_int_eq(*extend_info->state, MOVING);

  destroy_backend();
}
END_TEST

START_TEST(test_user_input_5) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);
  UserAction_t ua = MOVE_DOWN;
  *extend_info->state = START;
  userInput(&ua, 0);
  ck_assert_int_eq(*extend_info->state, SPAWN);

  destroy_backend();
}
END_TEST

START_TEST(test_user_input_6) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);
  UserAction_t ua = MOVE_DOWN;
  *extend_info->state = SPAWN;
  userInput(&ua, 0);
  ck_assert_int_eq(*extend_info->state, MOVING);

  destroy_backend();
}
END_TEST

START_TEST(test_user_input_7) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);
  UserAction_t ua = MOVE_DOWN;
  *extend_info->state = COLLIDE;
  userInput(&ua, 0);
  ck_assert_int_eq(*extend_info->state, SPAWN);

  destroy_backend();
}
END_TEST

START_TEST(test_user_input_8) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);
  UserAction_t ua = MOVE_DOWN;
  *extend_info->state = MOVING;
  userInput(&ua, 0);
  ck_assert_int_eq(*extend_info->state, MOVING);

  destroy_backend();
}
END_TEST

START_TEST(test_user_input_9) {
  ExtendGameInfo_t *extend_info = init_backend();
  ck_assert_ptr_ne(extend_info, NULL);
  ck_assert_ptr_ne(extend_info->game_info, NULL);
  ck_assert_ptr_ne(extend_info->state, NULL);
  ck_assert_ptr_ne(extend_info->coords, NULL);
  UserAction_t ua = MOVE_DOWN;
  *extend_info->state = GAMEOVER;
  userInput(&ua, 0);
  ck_assert_int_eq(*extend_info->state, GAMEOVER);

  destroy_backend();
}
END_TEST

Suite *tetris_suite(void) {
  Suite *s;
  TCase *tc_init_game_info, *tc_init_coords, *tc_init_state, *tc_init_figure,
      *tc_process_left, *tc_process_right, *tc_process_down, *tc_move_figure,
      *tc_spawn_figure, *tc_fill_figure, *tc_check_not_null, *tc_copy_matrix,
      *tc_update_field, *tc_update_current_state, *tc_is_overflow,
      *tc_attach_figure, *tc_remove_full_line, *tc_rotate_figure,
      *tc_save_score, *tc_handle_collision, *tc_change_thread_status,
      *tc_get_game_info, *tc_get_game_state, *tc_falling, *tc_get_signal,
      *tc_user_input;

  s = suite_create("tetris");
  tc_init_game_info = tcase_create("init game info");
  tcase_add_test(tc_init_game_info, test_init_game_info_1);
  tcase_add_test(tc_init_game_info, test_init_game_info_2);

  suite_add_tcase(s, tc_init_game_info);

  tc_init_coords = tcase_create("init coords");
  tcase_add_test(tc_init_coords, test_init_coords_1);

  suite_add_tcase(s, tc_init_coords);

  tc_init_state = tcase_create("init state");
  tcase_add_test(tc_init_state, test_init_state_1);

  suite_add_tcase(s, tc_init_state);

  tc_init_figure = tcase_create("init figure");
  tcase_add_test(tc_init_figure, test_init_figure_1);

  suite_add_tcase(s, tc_init_figure);

  tc_process_left = tcase_create("process left");
  tcase_add_test(tc_process_left, test_process_left_1);

  suite_add_tcase(s, tc_process_left);

  tc_process_right = tcase_create("process right");
  tcase_add_test(tc_process_right, test_process_right_1);

  suite_add_tcase(s, tc_process_right);

  tc_process_down = tcase_create("process down");
  tcase_add_test(tc_process_down, test_process_down_1);
  tcase_add_test(tc_process_down, test_process_down_2);

  suite_add_tcase(s, tc_process_down);

  tc_move_figure = tcase_create("move figure");
  tcase_add_test(tc_move_figure, test_move_figure_1);
  tcase_add_test(tc_move_figure, test_move_figure_2);
  tcase_add_test(tc_move_figure, test_move_figure_3);
  tcase_add_test(tc_move_figure, test_move_figure_4);

  suite_add_tcase(s, tc_move_figure);

  tc_spawn_figure = tcase_create("spawn figure");
  tcase_add_test(tc_spawn_figure, test_spawn_figure_1);

  suite_add_tcase(s, tc_spawn_figure);

  tc_fill_figure = tcase_create("fill figure");
  tcase_add_test(tc_fill_figure, test_fill_figure_1);
  tcase_add_test(tc_fill_figure, test_fill_figure_2);
  tcase_add_test(tc_fill_figure, test_fill_figure_3);
  tcase_add_test(tc_fill_figure, test_fill_figure_4);
  tcase_add_test(tc_fill_figure, test_fill_figure_5);
  tcase_add_test(tc_fill_figure, test_fill_figure_6);
  tcase_add_test(tc_fill_figure, test_fill_figure_7);
  tcase_add_test(tc_fill_figure, test_fill_figure_8);

  suite_add_tcase(s, tc_fill_figure);

  tc_check_not_null = tcase_create("check not null");
  tcase_add_test(tc_check_not_null, test_check_not_null_1);

  suite_add_tcase(s, tc_check_not_null);

  tc_copy_matrix = tcase_create("copy matrix");
  tcase_add_test(tc_copy_matrix, test_copy_matrix_1);

  suite_add_tcase(s, tc_copy_matrix);

  tc_update_field = tcase_create("update field");
  tcase_add_test(tc_update_field, test_update_field_1);
  tcase_add_test(tc_update_field, test_update_field_2);

  suite_add_tcase(s, tc_update_field);

  tc_update_current_state = tcase_create("update current state");
  tcase_add_test(tc_update_current_state, test_update_current_state_1);

  suite_add_tcase(s, tc_update_current_state);

  tc_is_overflow = tcase_create("is overflow");
  tcase_add_test(tc_is_overflow, test_is_overflow_1);
  tcase_add_test(tc_is_overflow, test_is_overflow_2);

  suite_add_tcase(s, tc_is_overflow);

  tc_attach_figure = tcase_create("attach figure");
  tcase_add_test(tc_attach_figure, test_attach_figure_1);

  suite_add_tcase(s, tc_attach_figure);

  tc_remove_full_line = tcase_create("remove full line");
  tcase_add_test(tc_remove_full_line, test_remove_full_line_1);
  tcase_add_test(tc_remove_full_line, test_remove_full_line_2);
  tcase_add_test(tc_remove_full_line, test_remove_full_line_3);
  tcase_add_test(tc_remove_full_line, test_remove_full_line_4);

  suite_add_tcase(s, tc_remove_full_line);

  tc_rotate_figure = tcase_create("rotate figure");
  tcase_add_test(tc_rotate_figure, test_rotate_figure_1);

  suite_add_tcase(s, tc_rotate_figure);

  tc_save_score = tcase_create("save score");
  tcase_add_test(tc_save_score, test_save_score_1);
  tcase_add_test(tc_save_score, test_save_score_2);
  tcase_add_test(tc_save_score, test_save_score_3);

  suite_add_tcase(s, tc_save_score);

  tc_handle_collision = tcase_create("handle collision");
  tcase_add_test(tc_handle_collision, test_handle_collision_1);
  tcase_add_test(tc_handle_collision, test_handle_collision_2);

  suite_add_tcase(s, tc_handle_collision);

  tc_change_thread_status = tcase_create("change thread status");
  tcase_add_test(tc_change_thread_status, test_change_thread_status_1);

  suite_add_tcase(s, tc_change_thread_status);

  tc_get_game_info = tcase_create("get game info");
  tcase_add_test(tc_get_game_info, test_get_game_info_1);

  suite_add_tcase(s, tc_get_game_info);

  tc_get_game_state = tcase_create("get state");
  tcase_add_test(tc_get_game_state, test_get_state_1);

  suite_add_tcase(s, tc_get_game_state);

  tc_falling = tcase_create("falling");
  tcase_add_test(tc_falling, test_falling_1);

  suite_add_tcase(s, tc_falling);

  tc_get_signal = tcase_create("get signal");
  tcase_add_test(tc_get_signal, test_get_signal_1);
  tcase_add_test(tc_get_signal, test_get_signal_2);
  tcase_add_test(tc_get_signal, test_get_signal_3);
  tcase_add_test(tc_get_signal, test_get_signal_4);
  tcase_add_test(tc_get_signal, test_get_signal_5);
  tcase_add_test(tc_get_signal, test_get_signal_6);
  tcase_add_test(tc_get_signal, test_get_signal_7);
  tcase_add_test(tc_get_signal, test_get_signal_8);
  tcase_add_test(tc_get_signal, test_get_signal_9);
  tcase_add_test(tc_get_signal, test_get_signal_10);

  suite_add_tcase(s, tc_get_signal);

  tc_user_input = tcase_create("user input");
  tcase_add_test(tc_user_input, test_user_input_1);
  tcase_add_test(tc_user_input, test_user_input_2);
  tcase_add_test(tc_user_input, test_user_input_3);
  tcase_add_test(tc_user_input, test_user_input_4);
  tcase_add_test(tc_user_input, test_user_input_5);
  tcase_add_test(tc_user_input, test_user_input_6);
  tcase_add_test(tc_user_input, test_user_input_7);
  tcase_add_test(tc_user_input, test_user_input_8);
  tcase_add_test(tc_user_input, test_user_input_9);

  suite_add_tcase(s, tc_user_input);

  return s;
}

int main(void) {
  int number_failed = 0;
  Suite *s;
  SRunner *sr;
  s = tetris_suite();
  sr = srunner_create(s);
  srunner_run_all(sr, CK_NORMAL);
  number_failed = srunner_ntests_failed(sr);
  srunner_free(sr);
  return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}