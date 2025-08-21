//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: minimalist
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define CAP 26
char board[CAP][CAP];
void print_board() {
  int i, j;
  for (i = 0; i < CAP; i++) {
    for (j = 0; j < CAP; j++) { printf("%c ", board[i][j]); }
    printf("\n");
  }
}
void init_board() {
  int i, j;
  for (i = 0; i < CAP; i++) {
    for (j = 0; j < CAP; j++) { board[i][j] = ' '; }
  }
}
int main() {
  int i, j, c, mx = 0, my, moves = 0;
  char dir;
  srand(time(NULL));
  init_board();
  board[rand() % CAP][rand() % CAP] = '*';
  while (moves++ < 500) {
    system("clear");
    print_board();
    printf("Moves:%d\tBest:%d %d\n", moves, mx, my);
    dir = getchar();
    if (dir == 'q') { break; }
    c = (int)dir - 65;
    if (c < 0 || c >= CAP || board[my][c] == 'X' || board[my][c] == '*') {
      continue;
    }
    i = my;
    j = c;
    while (board[i][j] == ' ') {
      board[i][j] = '+';
      if (i - 1 >= 0 && board[i - 1][j] == '*') {
        board[i - 1][j] = 'X';
        mx = i - 1;
        my = j;
      } else if (i + 1 < CAP && board[i + 1][j] == '*') {
        board[i + 1][j] = 'X';
        mx = i + 1;
        my = j;
      } else if (j - 1 >= 0 && board[i][j - 1] == '*') {
        board[i][j - 1] = 'X';
        mx = i;
        my = j - 1;
      } else if (j + 1 < CAP && board[i][j + 1] == '*') {
        board[i][j + 1] = 'X';
        mx = i;
        my = j + 1;
      } else
        break;
      i = mx;
      j = my;
    }
  }
  printf("\nYou Lose\n");
  return 0;
}