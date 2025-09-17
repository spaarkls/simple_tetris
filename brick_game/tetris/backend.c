#include "backend.h"

#include "helpers/backend_helper.h"
#include "helpers/backend_object.h"

ExtendGameInfo_t *init_backend() {
  ExtendGameInfo_t *extend_info = get_game_state();
  if (!extend_info->status) {
    pthread_mutex_init(&extend_info->mtx, NULL);
    extend_info->status = 1;
  }
  srand(time(NULL));

  extend_info->game_info = NULL;
  extend_info->coords = NULL;
  extend_info->state = NULL;
  extend_info->current_figure = NULL;

  init_game_info(extend_info);
  init_coords(extend_info);
  init_state(extend_info);
  init_figure(extend_info);

  return extend_info;
}

void destroy_backend(void) {
  ExtendGameInfo_t *extend_info = get_game_state();
  pthread_mutex_destroy(&extend_info->mtx);
  destroy_game_info(extend_info);
  destroy_coords(extend_info);
  destroy_state(extend_info);
  destroy_figure(extend_info);
}

GameInfo_t *updateCurrentState(void) {
  ExtendGameInfo_t *extend_info = get_game_state();
  update_field(extend_info);
  return extend_info->game_info;
}

void userInput(UserAction_t *user_action, int hold) {
  ExtendGameInfo_t *extend_info = get_game_state();
  if (*user_action == EXIT) {
    *extend_info->state = EXIT_STATE;
    save_score(extend_info);

  } else if (*user_action == PAUSE) {
    if (extend_info->game_info->pause) {
      extend_info->game_info->pause = 0;
    } else {
      extend_info->game_info->pause = 1;
    }

  } else if (*user_action == ROTATE && !extend_info->game_info->pause) {
    rotate_figure(extend_info);
    *extend_info->state = MOVING;

  } else if (*extend_info->state == START) {
    *extend_info->state = SPAWN;

  } else if (*extend_info->state == SPAWN) {
    spawn_figure(extend_info);
    *extend_info->state = MOVING;

  } else if (*extend_info->state == COLLIDE) {
    handle_collision(extend_info);

  } else if (*extend_info->state == MOVING && !extend_info->game_info->pause) {
    move_figure(user_action, extend_info);

  } else if (*extend_info->state == GAMEOVER) {
    save_score(extend_info);
  }
}

void *falling(void *extend_info) {
  while (1) {
    ExtendGameInfo_t *info = (ExtendGameInfo_t *)extend_info;
    int base_timeout = 1200;
    int timeout = base_timeout - (info->game_info->speed * 100);
    poll(NULL, 0, timeout);

    pthread_mutex_lock(&info->mtx);
    if (!info->status) {
      pthread_mutex_unlock(&info->mtx);
      break;
    }
    if (*info->state == MOVING && !info->game_info->pause) process_down(info);

    pthread_mutex_unlock(&info->mtx);
  }
  return NULL;
}

GameState_t *get_state(ExtendGameInfo_t *extend_info) {
  return extend_info->state;
}

void change_thread_status(ExtendGameInfo_t *extend_info) {
  if (extend_info->status)
    extend_info->status = 0;
  else
    extend_info->status = 1;
}

GameInfo_t *get_game_info(ExtendGameInfo_t *extend_info) {
  return extend_info->game_info;
}
