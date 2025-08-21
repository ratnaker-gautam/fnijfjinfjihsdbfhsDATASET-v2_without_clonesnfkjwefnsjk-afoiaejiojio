//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: retro
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define W 10
#define H 10
#define D 2

char board[H][W][D];
int open[H][W];
int score;

void init() {
  int i, j, k;
  char c[13] = "PAIRSPAIRS";
  srand(time(NULL));
  for (i = 0; i < H; i++)
    for (j = 0; j < W; j++)
      for (k = 0; k < D; k++)
        board[i][j][k] = c[rand() % 10];
}

void print() {
  int i, j;
  printf("  ");
  for (i = 0; i < W; i++)
    printf("%2d ", i);
  printf("\n");
  for (i = 0; i < H; i++) {
    printf("%2d ", i);
    for (j = 0; j < W; j++)
      printf("%c  ", open[i][j] ? board[i][j][0] : '*');
    printf("\n");
  }
  printf("Score: %d\n", score);
}

int check(int x1, int y1, int x2, int y2) {
  return open[y1][x1] && open[y2][x2] && board[y1][x1][0] == board[y2][x2][0];
}

void main() {
  int x1, y1, x2, y2;
  init();
  while (1) {
    print();
    printf("Enter first card (x y): ");
    scanf("%d %d", &x1, &y1);
    open[y1][x1] = 1;
    print();
    printf("Enter second card (x y): ");
    scanf("%d %d", &x2, &y2);
    open[y2][x2] = 1;
    if (check(x1, y1, x2, y2)) {
      score++;
      printf("Correct! Score: %d\n", score);
      if (score == H * W / 2) {
        printf("You win!\n");
        break;
      }
    } else {
      printf("Incorrect!\n");
      open[y1][x1] = open[y2][x2] = 0;
    }
  }
}