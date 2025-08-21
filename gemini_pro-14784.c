//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 3

char board[BOARD_SIZE][BOARD_SIZE];
int player_turn = 1; // 1 = player 1, 2 = player 2

void print_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

int check_winner() {
  // Check rows
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != ' ') {
      return board[i][0] == 'X' ? 1 : 2;
    }
  }

  // Check columns
  for (int j = 0; j < BOARD_SIZE; j++) {
    if (board[0][j] == board[1][j] && board[1][j] == board[2][j] && board[0][j] != ' ') {
      return board[0][j] == 'X' ? 1 : 2;
    }
  }

  // Check diagonals
  if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != ' ') {
    return board[0][0] == 'X' ? 1 : 2;
  }
  if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != ' ') {
    return board[0][2] == 'X' ? 1 : 2;
  }

  // Check for draw
  int num_empty_cells = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        num_empty_cells++;
      }
    }
  }
  if (num_empty_cells == 0) {
    return 0;
  }

  // No winner yet
  return -1;
}

int minimax(int depth, int maximizing_player) {
  int winner = check_winner();
  if (winner != -1) {
    return winner == 1 ? 10 : -10; // 10 for player 1 win, -10 for player 2 win
  }

  if (depth == 0) {
    return 0; // Tie
  }

  int best_score = maximizing_player == 1 ? -1000 : 1000;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        board[i][j] = maximizing_player == 1 ? 'X' : 'O';
        int score = -minimax(depth - 1, !maximizing_player);
        board[i][j] = ' ';
        best_score = maximizing_player == 1 ? fmax(best_score, score) : fmin(best_score, score);
      }
    }
  }

  return best_score;
}

void get_ai_move() {
  int best_score = -1000;
  int best_move_i = -1;
  int best_move_j = -1;

  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        board[i][j] = 'X';
        int score = minimax(2, 0);
        board[i][j] = ' ';
        if (score > best_score) {
          best_score = score;
          best_move_i = i;
          best_move_j = j;
        }
      }
    }
  }

  board[best_move_i][best_move_j] = 'X';
}

void game_loop() {
  while (1) {
    print_board();

    if (player_turn == 1) {
      int x, y;
      printf("Player 1, enter your move (x, y): ");
      scanf("%d %d", &x, &y);
      if (board[x - 1][y - 1] == ' ') {
        board[x - 1][y - 1] = 'O';
        player_turn = 2;
      } else {
        printf("Invalid move, try again.\n");
      }
    } else {
      get_ai_move();
      player_turn = 1;
    }

    int winner = check_winner();
    if (winner != -1) {
      print_board();
      printf("Player %d wins!\n", winner);
      break;
    }
  }
}

int main() {
  // Initialize the board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = ' ';
    }
  }

  game_loop();

  return 0;
}