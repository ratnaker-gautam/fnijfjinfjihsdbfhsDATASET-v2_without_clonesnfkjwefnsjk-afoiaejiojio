//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  srand(time(NULL));
  int direction = rand() % 4;
  int speed = rand() % 10 + 1;
  char key;

  while (1) {
    printf("Press a key: ");
    key = getchar();

    switch (key) {
      case 'w':
        direction = 0;
        break;
      case 'a':
        direction = 1;
        break;
      case 's':
        direction = 2;
        break;
      case 'd':
        direction = 3;
        break;
      case 'q':
        exit(0);
        break;
    }

    switch (direction) {
      case 0:
        printf("Going forward at %d km/h\n", speed);
        break;
      case 1:
        printf("Going left at %d km/h\n", speed);
        break;
      case 2:
        printf("Going back at %d km/h\n", speed);
        break;
      case 3:
        printf("Going right at %d km/h\n", speed);
        break;
    }

    sleep(1);
  }
}