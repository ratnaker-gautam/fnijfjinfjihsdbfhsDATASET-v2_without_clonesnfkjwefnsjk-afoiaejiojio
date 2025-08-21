//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
  system("clear");

  char map[20][20] = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

  int x_pos = 0;
  int y_pos = 0;
  int direction = 0;

  map[x_pos][y_pos] = 1;

  char input_buffer[256] = "";

  while (1)
  {
    system("clear");

    draw_map(map);

    printf("Your position: (%d, %d)\n", x_pos, y_pos);

    printf("Enter direction (w, a, s, d): ");

    scanf("%s", input_buffer);

    if (strcmp(input_buffer, "w") == 0)
    {
      direction = 0;
    }
    else if (strcmp(input_buffer, "a") == 0)
    {
      direction = 1;
    }
    else if (strcmp(input_buffer, "s") == 0)
    {
      direction = 2;
    }
    else if (strcmp(input_buffer, "d") == 0)
    {
      direction = 3;
    }

    switch (direction)
    {
      case 0:
        y_pos--;
        break;
      case 1:
        x_pos--;
        break;
      case 2:
        y_pos++;
        break;
      case 3:
        x_pos++;
        break;
    }

    if (map[x_pos][y_pos] == 2)
    {
      printf("Game Over!\n");
      break;
    }

    map[x_pos][y_pos] = 1;
  }

  return 0;
}

void draw_map(char **map)
{
  for (int y = 0; y < 20; y++)
  {
    for (int x = 0; x < 20; x++)
    {
      printf("%c ", map[x][y]);
    }

    printf("\n");
  }
}