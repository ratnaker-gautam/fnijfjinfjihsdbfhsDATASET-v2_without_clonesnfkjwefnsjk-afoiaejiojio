//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  system("clear");
  srand(time(NULL));

  int map[20][20] = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

  int x = rand() % 20;
  int y = rand() % 20;

  map[x][y] = 1;

  char direction = ' ';

  while (direction != 'q') {
    system("clear");

    for (int i = 0; i < 20; i++) {
      for (int j = 0; j < 20; j++) {
        if (map[i][j] == 1) {
          printf("* ");
        } else {
          printf("  ");
        }
      }
      printf("\n");
    }

    printf("Your position: (%d, %d)\n", x, y);

    printf("Enter direction (w, a, s, d, q): ");
    scanf("%c", &direction);

    switch (direction) {
      case 'w':
        y--;
        break;
      case 'a':
        x--;
        break;
      case 's':
        y++;
        break;
      case 'd':
        x++;
        break;
      case 'q':
        break;
      default:
        printf("Invalid input.\n");
    }

    if (map[x][y] == 1) {
      printf("You have reached the goal!\n");
      direction = 'q';
    } else if (x < 0 || x >= 20 || y < 0 || y >= 20) {
      printf("You have reached the border.\n");
      direction = 'q';
    }
  }

  return 0;
}