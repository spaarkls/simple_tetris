#include "fsm.h"

UserAction_t get_signal(int user_input) {
  UserAction_t rc = 0;
  switch (user_input) {
    case KEY_UP:
      rc = MOVE_UP;
      break;
    case KEY_DOWN:
      rc = MOVE_DOWN;
      break;
    case KEY_LEFT:
      rc = MOVE_LEFT;
      break;
    case KEY_RIGHT:
      rc = MOVE_RIGHT;
      break;
    case CHAR_Q:
      rc = EXIT;
      break;
    case ESCAPE:
      rc = ESCAPE_BTN;
      break;
    case KEY_ENTER:
    case '\n':
    case '\r':
      rc = ENTER_BTN;
      break;
    case CHAR_Z:
      rc = ROTATE;
      break;
    case CHAR_P:
      rc = PAUSE;
      break;

    default:
      rc = NOSIG;
      break;
  }
  return rc;
}