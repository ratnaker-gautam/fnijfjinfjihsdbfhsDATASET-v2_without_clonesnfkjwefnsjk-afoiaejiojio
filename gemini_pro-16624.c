//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 3
#define EMPTY 0
#define PLAYER_ONE 1
#define PLAYER_TWO 2
#define DRAW 3

int board[BOARD_SIZE][BOARD_SIZE];
int current_player;
int winner;

void initialize_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = EMPTY;
    }
  }
}

void print_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      switch (board[i][j]) {
        case EMPTY:
          printf(" ");
          break;
        case PLAYER_ONE:
          printf("X");
          break;
        case PLAYER_TWO:
          printf("O");
          break;
      }
    }
    printf("\n");
  }
}

int check_winner() {
  // Check rows
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] != EMPTY && board[i][0] == board[i][1] && board[i][0] == board[i][2]) {
      return board[i][0];
    }
  }

  // Check columns
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[0][i] != EMPTY && board[0][i] == board[1][i] && board[0][i] == board[2][i]) {
      return board[0][i];
    }
  }

  // Check diagonals
  if (board[0][0] != EMPTY && board[0][0] == board[1][1] && board[0][0] == board[2][2]) {
    return board[0][0];
  }
  if (board[0][2] != EMPTY && board[0][2] == board[1][1] && board[0][2] == board[2][0]) {
    return board[0][2];
  }

  return DRAW;
}

int get_best_move() {
  int best_move = -1;
  int best_score = -100;

  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == EMPTY) {
        board[i][j] = current_player;
        int score = minimax(1, current_player == PLAYER_ONE ? PLAYER_TWO : PLAYER_ONE);
        board[i][j] = EMPTY;

        if (score > best_score) {
          best_score = score;
          best_move = i * BOARD_SIZE + j;
        }
      }
    }
  }

  return best_move;
}

int minimax(int depth, int player) {
  int winner = check_winner();

  if (winner != EMPTY) {
    if (winner == DRAW) {
      return 0;
    } else if (winner == player) {
      return 1;
    } else {
      return -1;
    }
  }

  if (depth == 0) {
    return 0;
  }

  int best_score;
  if (player == current_player) {
    best_score = -100;
    for (int i = 0; i < BOARD_SIZE; i++) {
      for (int j = 0; j < BOARD_SIZE; j++) {
        if (board[i][j] == EMPTY) {
          board[i][j] = player;
          int score = minimax(depth - 1, current_player == PLAYER_ONE ? PLAYER_TWO : PLAYER_ONE);
          board[i][j] = EMPTY;

          if (score > best_score) {
            best_score = score;
          }
        }
      }
    }
  } else {
    best_score = 100;
    for (int i = 0; i < BOARD_SIZE; i++) {
      for (int j = 0; j < BOARD_SIZE; j++) {
        if (board[i][j] == EMPTY) {
          board[i][j] = player;
          int score = minimax(depth - 1, current_player == PLAYER_ONE ? PLAYER_TWO : PLAYER_ONE);
          board[i][j] = EMPTY;

          if (score < best_score) {
            best_score = score;
          }
        }
      }
    }
  }

  return best_score;
}

void play_game() {
  initialize_board();
  current_player = PLAYER_ONE;

  while (winner == EMPTY) {
    print_board();

    int move;
    if (current_player == PLAYER_ONE) {
      move = get_best_move();
    } else {
      printf("Enter your move (row, column): ");
      scanf("%d %d", &move, &move);
      move--;
    }

    int row = move / BOARD_SIZE;
    int col = move % BOARD_SIZE;

    if (board[row][col] != EMPTY) {
      printf("Invalid move!\n");
    } else {
      board[row][col] = current_player;
      winner = check_winner();
      current_player = current_player == PLAYER_ONE ? PLAYER_TWO : PLAYER_ONE;
    }
  }

  print_board();

  switch (winner) {
    case PLAYER_ONE:
      printf("Player One wins!\n");
      break;
    case PLAYER_TWO:
      printf("Player Two wins!\n");
      break;
    case DRAW:
      printf("Draw!\n");
      break;
  }
}

int main() {
  play_game();
  return 0;
}