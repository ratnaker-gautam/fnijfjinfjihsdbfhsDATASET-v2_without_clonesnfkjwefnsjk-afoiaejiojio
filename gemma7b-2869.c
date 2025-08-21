//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DELAY 50

void move_c_robot(int direction, int distance)
{
  switch (direction)
  {
    case 0:
      for (int i = 0; i < distance; i++)
      {
        printf("Forward\n");
        sleep(DELAY);
      }
      break;
    case 1:
      for (int i = 0; i < distance; i++)
      {
        printf("Right\n");
        sleep(DELAY);
      }
      break;
    case 2:
      for (int i = 0; i < distance; i++)
      {
        printf("Back\n");
        sleep(DELAY);
      }
      break;
    case 3:
      for (int i = 0; i < distance; i++)
      {
        printf("Left\n");
        sleep(DELAY);
      }
      break;
  }
}

int main()
{
  srand(time(NULL));
  int direction = rand() % 4;
  int distance = rand() % 10 + 1;

  move_c_robot(direction, distance);

  return 0;
}