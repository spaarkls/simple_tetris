/**
 * @file backend_helper.с
 * @brief Основные константы и функции-помощники для игры backend.c.
 */

#include "backend_helper.h"

#include "backend_object.h"

/**
 * @brief Максимальная длина строки с рекордом в файле.
 */
#undef MAX_LEN_SCORE_IN_FILE
#define MAX_LEN_SCORE_IN_FILE 30

/**
 * @brief Начальная координата X для спавна фигуры.
 */
#undef START_x
#define START_X MAX_WIDTH_BLOCKS / 2

/**
 * @brief Начальная координата Y для спавна фигуры.
 */
#undef START_Y
#define START_Y 0

/**
 * @enum scores
 * @brief Очки за удаление линий.
 *
 * @param ONE_LINE_SCORE Очки за одну линию.
 * @param TWO_LINE_SCORE Очки за две линии одновременно.
 * @param THREE_LINE_SCORE Очки за три линии одновременно.
 * @param FOUR_AND_MORE_LINE_SCORE Очки за четыре и более линий одновременно.
 */
enum scores {
  ONE_LINE_SCORE = 100,
  TWO_LINE_SCORE = 300,
  THREE_LINE_SCORE = 700,
  FOUR_AND_MORE_LINE_SCORE = 1500
};

ExtendGameInfo_t *get_game_state(void) {
  static ExtendGameInfo_t extend_info;
  return &extend_info;
}

void clear_moving_figure(ExtendGameInfo_t *info) {
  for (int i = 0; i < FIGURE_SIZE; i++) {
    for (int j = 0; j < FIGURE_SIZE; j++) {
      int x = info->prev_coords.x + j;
      int y = info->prev_coords.y + i;

      if (info->current_figure[i][j] && y >= 0 && y < MAX_ROWS && x >= 0 &&
          x < MAX_COLUMN) {
        if (info->game_info->field[y][x] == 2) {
          info->game_info->field[y][x] = 0;
        }
      }
    }
  }
}

void attach_figure(ExtendGameInfo_t *info) {
  for (int i = 0; i < FIGURE_SIZE; i++) {
    for (int j = 0; j < FIGURE_SIZE; j++) {
      int x = info->coords->x + j;
      int y = info->coords->y + i;
      if (info->current_figure[i][j] && y >= 0 && y < MAX_ROWS && x >= 0 &&
          x < MAX_COLUMN) {
        info->game_info->field[y][x] = 1;
      }
    }
  }
}

int check_collision(ExtendGameInfo_t *info, int dx, int dy) {
  for (int i = 0; i < FIGURE_SIZE; i++) {
    for (int j = 0; j < FIGURE_SIZE; j++) {
      if (info->current_figure[i][j]) {
        int x = info->coords->x + j + dx;
        int y = info->coords->y + i + dy;
        if (y >= MAX_ROWS || x < 0 || x >= MAX_COLUMN ||
            (y >= 0 && info->game_info->field[y][x] == 1)) {
          return 1;
        }
      }
    }
  }
  return 0;
}

void copy_matrix(int **dst, int **src, int src_size_row, int src_size_col) {
  for (int i = 0; i < src_size_row; i++) {
    for (int j = 0; j < src_size_col; j++) {
      dst[i][j] = 0;
    }
  }

  for (int i = 0; i < src_size_row; i++) {
    for (int j = 0; j < src_size_col; j++) {
      dst[i][j] = src[i][j];
    }
  }
}

void update_field(ExtendGameInfo_t *extend_info) {
  clear_moving_figure(extend_info);

  for (int i = 0; i < FIGURE_SIZE; i++) {
    for (int j = 0; j < FIGURE_SIZE; j++) {
      if (extend_info->current_figure[i][j]) {
        int x = extend_info->coords->x + j;
        int y = extend_info->coords->y + i;
        if (y >= 0 && y < MAX_ROWS && x >= 0 && x < MAX_COLUMN &&
            extend_info->game_info->field[y][x] == 0) {
          extend_info->game_info->field[y][x] = 2;
        }
      }
    }
  }

  if (extend_info->status == 2) {
    for (int i = 0; i < MAX_ROWS; i++) {
      for (int j = 0; j < MAX_COLUMN; j++) {
        if (extend_info->game_info->field[i][j] == 2) {
          extend_info->game_info->field[i][j] = 0;
        }
      }
    }
    extend_info->status = 1;
  }
}

void remove_full_lines(ExtendGameInfo_t *info) {
  int lines_cleared = 0;

  for (int i = 0; i < MAX_ROWS; i++) {
    int is_full = 1;
    for (int j = 0; j < MAX_COLUMN; j++) {
      if (info->game_info->field[i][j] != 1) {
        is_full = 0;
        break;
      }
    }

    if (is_full) {
      lines_cleared++;
      for (int k = i; k > 0; k--) {
        for (int j = 0; j < MAX_COLUMN; j++) {
          info->game_info->field[k][j] = info->game_info->field[k - 1][j];
          if (info->game_info->field[k][j] == 2) {
            info->game_info->field[k][j] = 0;
          }
        }
      }
      // for (int j = 0; j < MAX_COLUMN; j++) {
      //     info->game_info->field[0][j] = 0;
      // }
    }
  }
  if (lines_cleared) {
    // info->coords->x = START_X / 2 + 1;
    // info->coords->y = START_Y;
    info->status = 2;
    // info->prev_coords.x = START_X / 2 + 1;
    // info->prev_coords.y = START_Y;
  }

  if (lines_cleared > 0) {
    if (lines_cleared == 1) {
      info->game_info->score += ONE_LINE_SCORE;
    } else if (lines_cleared == 2) {
      info->game_info->score += TWO_LINE_SCORE;
    } else if (lines_cleared == 3) {
      info->game_info->score += THREE_LINE_SCORE;
    } else {
      info->game_info->score += FOUR_AND_MORE_LINE_SCORE;
    }

    info->game_info->speed = info->game_info->score / 600 + 1;
    if (info->game_info->speed > 10) {
      info->game_info->speed = 10;
    }

    if (info->game_info->score > info->game_info->high_score) {
      info->game_info->high_score = info->game_info->score;
    }
  }
}

int is_overflow(ExtendGameInfo_t *extend_info) {
  for (int j = 0; j < MAX_COLUMN; j++) {
    if (extend_info->game_info->field[0][j] == 1) {
      *extend_info->state = GAMEOVER;
      return 1;
    }
  }
  return 0;
}

void rotate_figure(ExtendGameInfo_t *info) {
  int temp[FIGURE_SIZE][FIGURE_SIZE] = {0};

  for (int i = 0; i < FIGURE_SIZE; i++) {
    for (int j = 0; j < FIGURE_SIZE; j++) {
      temp[j][FIGURE_SIZE - 1 - i] = info->current_figure[i][j];
    }
  }

  int collision = 0;
  for (int i = 0; i < FIGURE_SIZE; i++) {
    for (int j = 0; j < FIGURE_SIZE; j++) {
      if (temp[i][j]) {
        int x = info->coords->x + j;
        int y = info->coords->y + i;
        if (y >= MAX_ROWS || x < 0 || x >= MAX_COLUMN ||
            (y >= 0 && info->game_info->field[y][x] == 1)) {
          collision = 1;
          break;
        }
      }
    }
    if (collision) break;
  }

  if (!collision) {
    info->prev_coords.x = info->coords->x;
    info->prev_coords.y = info->coords->y;
    clear_moving_figure(info);

    for (int i = 0; i < FIGURE_SIZE; i++) {
      for (int j = 0; j < FIGURE_SIZE; j++) {
        info->current_figure[i][j] = temp[i][j];
      }
    }
  }
}

void save_score(ExtendGameInfo_t *extend_info) {
  if (*extend_info->state == GAMEOVER || *extend_info->state == EXIT_STATE) {
    int fd = open("score.txt", O_RDONLY | O_CREAT, 0644);
    if (fd == -1) {
      close(fd);
      fprintf(stderr, "Erorr open and create file!\n");
      exit(1);

    } else {
      char score[MAX_LEN_SCORE_IN_FILE] = {0};
      ssize_t count_bytes = read(fd, score, MAX_LEN_SCORE_IN_FILE);
      if (count_bytes == -1) {
        close(fd);
        fprintf(stderr, "Error read\n");
        exit(1);
      }
      if (atoi(score) < extend_info->game_info->score) {
        close(fd);
        fd = open("score.txt", O_WRONLY | O_TRUNC);
        char new_score[MAX_LEN_SCORE_IN_FILE];
        sprintf(new_score, "%d", extend_info->game_info->score);
        write(fd, new_score, strlen(new_score));
        close(fd);
      }
    }
  }
}

void spawn_figure(ExtendGameInfo_t *extend_info) {
  copy_matrix(extend_info->current_figure, extend_info->game_info->next,
              FIGURE_SIZE, FIGURE_SIZE);

  fill_figure(rand() % COUNT_FIGURE, extend_info->game_info->next);

  extend_info->coords->x = START_X / 2 + 1;
  extend_info->coords->y = START_Y;

  extend_info->prev_coords.x = extend_info->coords->x;
  extend_info->prev_coords.y = extend_info->coords->y;
}

void fill_figure(int random_type, int **figure) {
  for (int i = 0; i < FIGURE_SIZE; i++)
    for (int j = 0; j < FIGURE_SIZE; j++) figure[i][j] = 0;

  switch (random_type) {
    case 0:
      figure[0][0] = figure[0][1] = figure[0][2] = figure[0][3] = 2;
      break;
    case 1:
      figure[0][0] = figure[1][0] = figure[1][1] = figure[1][2] = 2;
      break;
    case 2:
      figure[0][2] = figure[1][0] = figure[1][1] = figure[1][2] = 2;
      break;
    case 3:
      figure[0][0] = figure[0][1] = figure[1][0] = figure[1][1] = 2;
      break;
    case 4:
      figure[0][1] = figure[0][2] = figure[1][0] = figure[1][1] = 2;
      break;
    case 5:
      figure[0][1] = figure[1][0] = figure[1][1] = figure[1][2] = 2;
      break;
    case 6:
      figure[0][0] = figure[0][1] = figure[1][1] = figure[1][2] = 2;
      break;

    default:
      break;
  }
}

void check_not_null(const void *ptr, const char *msg_error) {
  if (ptr == NULL) {
    perror(msg_error);
    exit(1);
  }
}

void process_left(ExtendGameInfo_t *info) {
  info->prev_coords.x = info->coords->x;
  info->prev_coords.y = info->coords->y;

  if (!check_collision(info, -1, 0)) {
    info->coords->x--;
  }
  *info->state = MOVING;
}

void process_right(ExtendGameInfo_t *info) {
  info->prev_coords.x = info->coords->x;
  info->prev_coords.y = info->coords->y;

  if (!check_collision(info, 1, 0)) {
    info->coords->x++;
  }
  *info->state = MOVING;
}

void process_down(ExtendGameInfo_t *info) {
  info->prev_coords.x = info->coords->x;
  info->prev_coords.y = info->coords->y;

  if (check_collision(info, 0, 1)) {
    *info->state = COLLIDE;

  } else {
    info->coords->y++;
    *info->state = MOVING;
  }
}

void handle_collision(ExtendGameInfo_t *info) {
  attach_figure(info);
  remove_full_lines(info);
  if (is_overflow(info)) {
    *info->state = GAMEOVER;
    save_score(info);

  } else {
    *info->state = SPAWN;
  }
}

void move_figure(UserAction_t *user_action, ExtendGameInfo_t *extend_info) {
  switch (*user_action) {
    case MOVE_DOWN:
      pthread_mutex_lock(&extend_info->mtx);
      process_down(extend_info);
      pthread_mutex_unlock(&extend_info->mtx);
      break;
    case MOVE_LEFT:
      process_left(extend_info);
      break;
    case MOVE_RIGHT:
      process_right(extend_info);
      break;
    default:
      break;
  }
  return;
}

void init_game_info(ExtendGameInfo_t *extend_info) {
  if (extend_info == NULL) {
    fprintf(stderr, "Error game info init\n");
    return;
  }
  extend_info->game_info = (GameInfo_t *)calloc(1, sizeof(GameInfo_t));
  check_not_null(extend_info->game_info, "init_game_info");

  extend_info->game_info->field = (int **)(calloc(MAX_ROWS, sizeof(int *)));
  check_not_null(extend_info->game_info->field, "init_game_info_field");

  for (int i = 0; i < MAX_ROWS; i++) {
    extend_info->game_info->field[i] = (int *)(calloc(MAX_COLUMN, sizeof(int)));
    check_not_null(extend_info->game_info->field[i], "init_game_info_field");
  }

  extend_info->game_info->next = (int **)(calloc(FIGURE_SIZE, sizeof(int *)));
  check_not_null(extend_info->game_info->next, "init_game_info_next");
  for (int i = 0; i < FIGURE_SIZE; i++) {
    extend_info->game_info->next[i] = (int *)(calloc(FIGURE_SIZE, sizeof(int)));
    check_not_null(extend_info->game_info->next[i], "init_game_info_next");
  }

  int fd = open("score.txt", O_RDONLY | O_CREAT, 0644);
  if (fd == -1) {
    close(fd);
    return;
  }
  char buffer[MAX_LEN_SCORE_IN_FILE] = {0};
  read(fd, buffer, MAX_LEN_SCORE_IN_FILE);
  if (strlen(buffer) == 0) {
    extend_info->game_info->high_score = 0;
  }
  extend_info->game_info->high_score = atoi(buffer);
  close(fd);
  extend_info->game_info->speed = 1;
}

void init_coords(ExtendGameInfo_t *extend_info) {
  extend_info->coords = (Coords_t *)calloc(1, sizeof(Coords_t));
  check_not_null(extend_info->coords, "init_coords");
  extend_info->coords->x = START_X + 1;
  extend_info->coords->y = START_Y;

  extend_info->prev_coords.x = START_X + 1;
  extend_info->prev_coords.y = START_Y;
}

void init_state(ExtendGameInfo_t *extend_info) {
  extend_info->state = (GameState_t *)calloc(1, sizeof(GameState_t));
  check_not_null(extend_info->state, "init_state");
  *extend_info->state = START;
}

void init_figure(ExtendGameInfo_t *extend_info) {
  extend_info->current_figure = (int **)(calloc(FIGURE_SIZE, sizeof(int *)));
  check_not_null(extend_info->current_figure, "init_figure");

  for (int i = 0; i < FIGURE_SIZE; i++) {
    extend_info->current_figure[i] = (int *)(calloc(FIGURE_SIZE, sizeof(int)));
    check_not_null(extend_info->current_figure[i], "init_figure");
  }
  fill_figure(rand() % FIGURE_SIZE, extend_info->game_info->next);
}

void destroy_game_info(ExtendGameInfo_t *extend_info) {
  for (int i = 0; i < MAX_ROWS; i++) {
    free(extend_info->game_info->field[i]);
    extend_info->game_info->field[i] = NULL;
  }
  free(extend_info->game_info->field);
  extend_info->game_info->field = NULL;

  for (int i = 0; i < FIGURE_SIZE; i++) {
    free(extend_info->game_info->next[i]);
    extend_info->game_info->next[i] = NULL;
  }
  free(extend_info->game_info->next);
  extend_info->game_info->next = NULL;

  free(extend_info->game_info);
  extend_info->game_info = NULL;
}

void destroy_coords(ExtendGameInfo_t *extend_info) {
  if (!extend_info->coords) {
    return;
  }
  free(extend_info->coords);
  extend_info->coords = NULL;
}

void destroy_state(ExtendGameInfo_t *extend_info) {
  if (!extend_info->state) {
    return;
  }
  free(extend_info->state);
  extend_info->state = NULL;
}

void destroy_figure(ExtendGameInfo_t *extend_info) {
  for (int i = 0; i < FIGURE_SIZE; i++) {
    free(extend_info->current_figure[i]);
    extend_info->current_figure[i] = NULL;
  }
  free(extend_info->current_figure);
  extend_info->current_figure = NULL;
}
