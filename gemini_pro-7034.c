//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_SIZE 8
#define HUMAN '1'
#define COMPUTER '2'

typedef struct {
  int x;
  int y;
  char piece;
} move;

char board[MAX_SIZE][MAX_SIZE];
char turn;
int game_over;

void init_board() {
  for (int i = 0; i < MAX_SIZE; i++) {
    for (int j = 0; j < MAX_SIZE; j++) {
      if ((i + j) % 2 == 0) {
        board[i][j] = ' ';
      } else {
        if (i < 3) {
          board[i][j] = COMPUTER;
        } else if (i > 4) {
          board[i][j] = HUMAN;
        } else {
          board[i][j] = ' ';
        }
      }
    }
  }
}

void print_board() {
  printf("   A B C D E F G H\n");
  for (int i = 0; i < MAX_SIZE; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < MAX_SIZE; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

int is_valid_move(move m) {
  if (m.x < 0 || m.x > MAX_SIZE - 1 || m.y < 0 || m.y > MAX_SIZE - 1) {
    return 0;
  }
  if (board[m.x][m.y] != ' ') {
    return 0;
  }
  return 1;
}

int is_valid_capture(move m) {
  if (!is_valid_move(m)) {
    return 0;
  }
  if (turn == HUMAN) {
    if (board[m.x - 1][m.y - 1] == COMPUTER && board[m.x - 2][m.y - 2] == ' ') {
      return 1;
    }
    if (board[m.x - 1][m.y + 1] == COMPUTER && board[m.x - 2][m.y + 2] == ' ') {
      return 1;
    }
  } else {
    if (board[m.x + 1][m.y - 1] == HUMAN && board[m.x + 2][m.y - 2] == ' ') {
      return 1;
    }
    if (board[m.x + 1][m.y + 1] == HUMAN && board[m.x + 2][m.y + 2] == ' ') {
      return 1;
    }
  }
  return 0;
}

int is_valid_move_or_capture(move m) {
  return is_valid_move(m) || is_valid_capture(m);
}

move get_human_move() {
  move m;
  while (1) {
    printf("Enter your move (e.g. A1): ");
    char move_string[3];
    scanf("%s", move_string);
    m.x = move_string[0] - 'A';
    m.y = move_string[1] - '1';
    if (is_valid_move_or_capture(m)) {
      break;
    } else {
      printf("Invalid move. Please try again.\n");
    }
  }
  return m;
}

move get_computer_move() {
  srand(time(NULL));
  move m;
  while (1) {
    m.x = rand() % MAX_SIZE;
    m.y = rand() % MAX_SIZE;
    if (is_valid_move_or_capture(m)) {
      break;
    }
  }
  return m;
}

void make_move(move m) {
  board[m.x][m.y] = turn;
  if (is_valid_capture(m)) {
    if (turn == HUMAN) {
      board[m.x - 1][m.y - 1] = ' ';
    } else {
      board[m.x + 1][m.y - 1] = ' ';
    }
  }
  turn = (turn == HUMAN) ? COMPUTER : HUMAN;
}

int is_game_over() {
  int human_count = 0;
  int computer_count = 0;
  for (int i = 0; i < MAX_SIZE; i++) {
    for (int j = 0; j < MAX_SIZE; j++) {
      if (board[i][j] == HUMAN) {
        human_count++;
      } else if (board[i][j] == COMPUTER) {
        computer_count++;
      }
    }
  }
  if (human_count == 0 || computer_count == 0) {
    return 1;
  } else {
    return 0;
  }
}

char get_winner() {
  int human_count = 0;
  int computer_count = 0;
  for (int i = 0; i < MAX_SIZE; i++) {
    for (int j = 0; j < MAX_SIZE; j++) {
      if (board[i][j] == HUMAN) {
        human_count++;
      } else if (board[i][j] == COMPUTER) {
        computer_count++;
      }
    }
  }
  if (human_count == 0) {
    return COMPUTER;
  } else if (computer_count == 0) {
    return HUMAN;
  } else {
    return ' ';
  }
}

int main() {
  init_board();
  turn = HUMAN;
  game_over = 0;
  while (!game_over) {
    print_board();
    if (turn == HUMAN) {
      move m = get_human_move();
      make_move(m);
    } else {
      move m = get_computer_move();
      make_move(m);
    }
    game_over = is_game_over();
  }
  print_board();
  char winner = get_winner();
  if (winner == HUMAN) {
    printf("Human wins!\n");
  } else if (winner == COMPUTER) {
    printf("Computer wins!\n");
  } else {
    printf("Draw!\n");
  }
  return 0;
}