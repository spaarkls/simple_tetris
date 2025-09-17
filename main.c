#include <pthread.h>
#include <stdbool.h>
#include <stdio.h>

#include "brick_game/tetris/backend.h"
#include "gui/cli/frontend.h"

int main(void) {
  UserAction_t s;
  pthread_t thread1;
  init_front();
  ExtendGameInfo_t *extend_info = init_backend();
  pthread_create(&thread1, NULL, falling, extend_info);
  int ch = 0;

  do {
    ch = getch();
    s = get_signal(ch);
  } while (s != ENTER_BTN && s != EXIT);

  if (s == ENTER_BTN) {
    clear_hello_screen();
    while (*get_state(extend_info) != EXIT_STATE &&
           *get_state(extend_info) != GAMEOVER) {
      ch = getch();
      s = get_signal(ch);
      userInput(&s, 0);
      GameInfo_t *game_info = updateCurrentState();
      screen_render(game_info);
      refresh();
    }
  }
  change_thread_status(extend_info);
  pthread_join(thread1, NULL);
  destroy_backend();
  endwin();
  return 0;
}
