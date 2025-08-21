//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  srand(time(NULL));

  int bingo[5][5];
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      bingo[i][j] = rand() % 90 + 1;
    }
  }

  int called[90];
  for (int i = 0; i < 90; i++) {
    called[i] = 0;
  }

  int player[5][5];
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      player[i][j] = rand() % 90 + 1;
    }
  }

  int winner = 0;
  while (!winner) {
    int number = rand() % 90 + 1;
    called[number - 1] = 1;
    printf("The number called is %d\n", number);

    for (int i = 0; i < 5; i++) {
      for (int j = 0; j < 5; j++) {
        if (player[i][j] == number) {
          player[i][j] = 0;
        }
      }
    }

    for (int i = 0; i < 5; i++) {
      int row = 1;
      int col = 1;
      for (int j = 0; j < 5; j++) {
        if (player[i][j] == 0) {
          row = 0;
        }
        if (player[j][i] == 0) {
          col = 0;
        }
      }
      if (row == 0 || col == 0) {
        winner = 1;
      }
    }

    int diag1 = 1;
    int diag2 = 1;
    for (int i = 0; i < 5; i++) {
      if (player[i][i] == 0) {
        diag1 = 0;
      }
      if (player[i][4 - i] == 0) {
        diag2 = 0;
      }
    }
    if (diag1 == 0 || diag2 == 0) {
      winner = 1;
    }
  }

  printf("Bingo!\n");
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      printf("%d ", player[i][j]);
    }
    printf("\n");
  }

  return 0;
}