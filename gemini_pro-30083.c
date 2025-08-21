//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIN_SCORE 10
#define BOARD_SIZE 10
#define PLAYER_CHAR 'O'
#define COMPUTER_CHAR 'X'
#define EMPTY_CHAR ' '
#define MAX_MOVES BOARD_SIZE * BOARD_SIZE

int board[BOARD_SIZE][BOARD_SIZE];
int player_score = 0;
int computer_score = 0;
int move_count = 0;

void init_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = EMPTY_CHAR;
    }
  }
}

void print_board() {
  printf("\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

int get_player_move() {
  int move;
  printf("Enter your move (1-10): ");
  scanf("%d", &move);
  return move;
}

int get_computer_move() {
  int move;
  srand(time(NULL));
  move = rand() % MAX_MOVES + 1;
  return move;
}

int check_win(int player) {
  char c = player == 1 ? PLAYER_CHAR : COMPUTER_CHAR;

  // Check rows
  for (int i = 0; i < BOARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == c) {
        count++;
      }
    }
    if (count == WIN_SCORE) {
      return 1;
    }
  }

  // Check columns
  for (int j = 0; j < BOARD_SIZE; j++) {
    int count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
      if (board[i][j] == c) {
        count++;
      }
    }
    if (count == WIN_SCORE) {
      return 1;
    }
  }

  // Check diagonals
  int count = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][i] == c) {
      count++;
    }
  }
  if (count == WIN_SCORE) {
    return 1;
  }

  count = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][BOARD_SIZE - i - 1] == c) {
      count++;
    }
  }
  if (count == WIN_SCORE) {
    return 1;
  }

  return 0;
}

void update_player_score() {
  player_score++;
}

void update_computer_score() {
  computer_score++;
}

int main() {
  printf("Welcome to Tic-Tac-Toe, Linus Torvalds Style!\n");
  printf("Get ready for some serious coding warfare!\n");

  init_board();

  while (move_count < MAX_MOVES) {
    int player_move = get_player_move();
    int row = (player_move - 1) / BOARD_SIZE;
    int col = (player_move - 1) % BOARD_SIZE;

    if (board[row][col] != EMPTY_CHAR) {
      printf("Invalid move, try again.\n");
      continue;
    }
    board[row][col] = PLAYER_CHAR;
    move_count++;

    if (check_win(1)) {
      printf("Player wins!\n");
      update_player_score();
      break;
    }

    int computer_move = get_computer_move();
    row = (computer_move - 1) / BOARD_SIZE;
    col = (computer_move - 1) % BOARD_SIZE;

    if (board[row][col] != EMPTY_CHAR) {
      continue;
    }
    board[row][col] = COMPUTER_CHAR;
    move_count++;

    if (check_win(2)) {
      printf("Computer wins!\n");
      update_computer_score();
      break;
    }
  }

  print_board();

  if (move_count == MAX_MOVES) {
    printf("It's a draw!\n");
  }

  printf("Player score: %d\n", player_score);
  printf("Computer score: %d\n", computer_score);

  return 0;
}