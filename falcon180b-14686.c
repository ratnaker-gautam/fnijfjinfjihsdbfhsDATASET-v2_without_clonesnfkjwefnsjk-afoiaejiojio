//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

int main() {
  int map[SIZE][SIZE];
  int x, y, i, j, k, dir;
  int start_x, start_y, end_x, end_y;
  char ch;
  time_t start_time, end_time;

  srand(time(NULL));
  for (i = 0; i < SIZE; i++) {
    for (j = 0; j < SIZE; j++) {
      map[i][j] = rand() % 2;
    }
  }

  printf("Enter start position (x y): ");
  scanf("%d %d", &start_x, &start_y);
  printf("Enter end position (x y): ");
  scanf("%d %d", &end_x, &end_y);

  start_time = time(NULL);

  x = start_x;
  y = start_y;
  dir = rand() % 4;

  while (x!= end_x || y!= end_y) {
    switch (dir) {
      case 0:
        y++;
        if (map[x][y] == 1) {
          dir = rand() % 2? 0 : 2;
        }
        break;
      case 1:
        x++;
        if (map[x][y] == 1) {
          dir = rand() % 2? 0 : 2;
        }
        break;
      case 2:
        y--;
        if (map[x][y] == 1) {
          dir = rand() % 2? 0 : 2;
        }
        break;
      case 3:
        x--;
        if (map[x][y] == 1) {
          dir = rand() % 2? 0 : 2;
        }
        break;
    }

    if (map[x][y] == 0) {
      map[x][y] = 1;
    }
  }

  end_time = time(NULL);

  printf("Path found:\n");
  for (i = start_x; i < end_x; i++) {
    for (j = start_y; j < end_y; j++) {
      if (map[i][j] == 1) {
        printf("*");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }

  printf("Time taken: %ld seconds\n", end_time - start_time);

  return 0;
}