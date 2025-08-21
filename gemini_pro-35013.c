//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 3

int board[SIZE][SIZE];
int player;
int moves;

void init_board() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      board[i][j] = 0;
    }
  }
}

void print_board() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      if (board[i][j] == 0) {
        printf(" ");
      } else if (board[i][j] == 1) {
        printf("X");
      } else if (board[i][j] == -1) {
        printf("O");
      }
    }
    printf("\n");
  }
}

int check_winner() {
  // Check rows
  for (int i = 0; i < SIZE; i++) {
    if (board[i][0] + board[i][1] + board[i][2] == 3) {
      return 1;
    } else if (board[i][0] + board[i][1] + board[i][2] == -3) {
      return -1;
    }
  }

  // Check columns
  for (int j = 0; j < SIZE; j++) {
    if (board[0][j] + board[1][j] + board[2][j] == 3) {
      return 1;
    } else if (board[0][j] + board[1][j] + board[2][j] == -3) {
      return -1;
    }
  }

  // Check diagonals
  if (board[0][0] + board[1][1] + board[2][2] == 3) {
    return 1;
  } else if (board[0][0] + board[1][1] + board[2][2] == -3) {
    return -1;
  }
  if (board[0][2] + board[1][1] + board[2][0] == 3) {
    return 1;
  } else if (board[0][2] + board[1][1] + board[2][0] == -3) {
    return -1;
  }

  return 0;
}

int minimax(int depth, int maximizing_player) {
  int winner = check_winner();
  if (winner != 0) {
    return winner * (SIZE * SIZE - moves);
  }

  if (moves == SIZE * SIZE) {
    return 0;
  }

  int best_score;
  if (maximizing_player) {
    best_score = -1000;
    for (int i = 0; i < SIZE; i++) {
      for (int j = 0; j < SIZE; j++) {
        if (board[i][j] == 0) {
          board[i][j] = 1;
          moves++;
          int score = minimax(depth + 1, 0);
          if (score > best_score) {
            best_score = score;
          }
          board[i][j] = 0;
          moves--;
        }
      }
    }
  } else {
    best_score = 1000;
    for (int i = 0; i < SIZE; i++) {
      for (int j = 0; j < SIZE; j++) {
        if (board[i][j] == 0) {
          board[i][j] = -1;
          moves++;
          int score = minimax(depth + 1, 1);
          if (score < best_score) {
            best_score = score;
          }
          board[i][j] = 0;
          moves--;
        }
      }
    }
  }

  return best_score;
}

int ai_move() {
  int best_score = -1000;
  int best_move_x = -1;
  int best_move_y = -1;
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      if (board[i][j] == 0) {
        board[i][j] = 1;
        moves++;
        int score = minimax(0, 0);
        if (score > best_score) {
          best_score = score;
          best_move_x = i;
          best_move_y = j;
        }
        board[i][j] = 0;
        moves--;
      }
    }
  }

  board[best_move_x][best_move_y] = 1;
  moves++;
  return 0;
}

int player_move() {
  int x, y;
  printf("Enter your move (row, column): ");
  scanf("%d %d", &x, &y);
  if (board[x - 1][y - 1] == 0) {
    board[x - 1][y - 1] = -1;
    moves++;
    return 0;
  } else {
    printf("Invalid move. Try again.\n");
    return -1;
  }
}

int main() {
  srand(time(NULL));
  init_board();
  player = 1;
  moves = 0;

  while (1) {
    print_board();

    if (player == 1) {
      if (player_move() == -1) {
        continue;
      }
    } else {
      ai_move();
    }

    int winner = check_winner();
    if (winner != 0) {
      print_board();
      if (winner == 1) {
        printf("Player wins!\n");
      } else if (winner == -1) {
        printf("AI wins!\n");
      } else {
        printf("Draw!\n");
      }
      break;
    }

    player *= -1;
  }

  return 0;
}