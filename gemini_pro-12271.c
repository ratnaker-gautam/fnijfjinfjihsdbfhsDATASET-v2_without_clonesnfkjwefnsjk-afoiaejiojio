//GEMINI-pro DATASET v1.0 Category: Game ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 4
#define GOAL 2048

int board[SIZE][SIZE];

void init_board() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      board[i][j] = 0;
    }
  }
  add_random_tile();
  add_random_tile();
}

void add_random_tile() {
  int i, j;
  do {
    i = rand() % SIZE;
    j = rand() % SIZE;
  } while (board[i][j] != 0);
  board[i][j] = (rand() % 10) == 0 ? 4 : 2;
}

void print_board() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      printf("%4d ", board[i][j]);
    }
    printf("\n");
  }
  printf("\n");
}

int move_left() {
  int score = 0;
  for (int i = 0; i < SIZE; i++) {
    for (int j = 1; j < SIZE; j++) {
      if (board[i][j] != 0) {
        int k = j - 1;
        while (k >= 0 && board[i][k] == 0) k--;
        if (k < 0 || board[i][j] != board[i][k]) {
          board[i][k + 1] = board[i][j];
          board[i][j] = 0;
          j = k + 1;
        } else {
          board[i][k] *= 2;
          score += board[i][k];
          board[i][j] = 0;
        }
      }
    }
  }
  return score;
}

int move_right() {
  int score = 0;
  for (int i = 0; i < SIZE; i++) {
    for (int j = SIZE - 2; j >= 0; j--) {
      if (board[i][j] != 0) {
        int k = j + 1;
        while (k < SIZE && board[i][k] == 0) k++;
        if (k == SIZE || board[i][j] != board[i][k]) {
          board[i][k - 1] = board[i][j];
          board[i][j] = 0;
          j = k - 1;
        } else {
          board[i][k] *= 2;
          score += board[i][k];
          board[i][j] = 0;
        }
      }
    }
  }
  return score;
}

int move_up() {
  int score = 0;
  for (int j = 0; j < SIZE; j++) {
    for (int i = 1; i < SIZE; i++) {
      if (board[i][j] != 0) {
        int k = i - 1;
        while (k >= 0 && board[k][j] == 0) k--;
        if (k < 0 || board[i][j] != board[k][j]) {
          board[k + 1][j] = board[i][j];
          board[i][j] = 0;
          i = k + 1;
        } else {
          board[k][j] *= 2;
          score += board[k][j];
          board[i][j] = 0;
        }
      }
    }
  }
  return score;
}

int move_down() {
  int score = 0;
  for (int j = 0; j < SIZE; j++) {
    for (int i = SIZE - 2; i >= 0; i--) {
      if (board[i][j] != 0) {
        int k = i + 1;
        while (k < SIZE && board[k][j] == 0) k++;
        if (k == SIZE || board[i][j] != board[k][j]) {
          board[k - 1][j] = board[i][j];
          board[i][j] = 0;
          i = k - 1;
        } else {
          board[k][j] *= 2;
          score += board[k][j];
          board[i][j] = 0;
        }
      }
    }
  }
  return score;
}

int game_over() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      if (board[i][j] == 0) return 0;
      if (i > 0 && board[i][j] == board[i - 1][j]) return 0;
      if (j > 0 && board[i][j] == board[i][j - 1]) return 0;
    }
  }
  return 1;
}

int main() {
  srand(time(NULL));
  init_board();
  int score = 0;
  while (!game_over()) {
    print_board();
    printf("Score: %d\n", score);
    char c = getchar();
    int s;
    switch (c) {
      case 'w': s = move_up(); break;
      case 'a': s = move_left(); break;
      case 's': s = move_down(); break;
      case 'd': s = move_right(); break;
      default: continue;
    }
    score += s;
    if (s != 0) add_random_tile();
    if (board[0][0] == GOAL) break;
  }
  print_board();
  if (board[0][0] == GOAL)
    printf("You win!\n");
  else
    printf("Game over!\n");
  return 0;
}