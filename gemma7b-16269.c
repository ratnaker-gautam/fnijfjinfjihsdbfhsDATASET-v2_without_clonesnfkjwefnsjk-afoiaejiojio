//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

void draw_invaders(int x, int y)
{
  printf(" ");
  for (int i = 0; i < x; i++)
  {
    printf("=");
  }
  printf("\n");
  for (int i = 0; i < y; i++)
  {
    printf("=");
  }
  printf("\n");
  return;
}

int main()
{
  int x = 20;
  int y = 10;
  int invaders_x = 0;
  int invaders_y = 0;
  int direction = 1;
  char key;

  draw_invaders(x, y);

  while (1)
  {
    key = getchar();

    if (key == 'a')
    {
      invaders_x--;
    }
    else if (key == 'd')
    {
      invaders_x++;
    }
    else if (key == 's')
    {
      invaders_y++;
    }
    else if (key == 'w')
    {
      invaders_y--;
    }
    else if (key == ' ')
    {
      direction = -direction;
    }

    draw_invaders(x, y);

    if (invaders_x >= x - 1 || invaders_x <= 0)
    {
      direction = -direction;
    }

    if (invaders_y >= y - 1)
    {
      printf("Game Over!");
      break;
    }

    sleep(0.1);
  }

  return 0;
}