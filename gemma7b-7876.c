//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 10
#define HEIGHT 10

int main()
{

  int x = 0, y = 0, ball_x = WIDTH / 2, ball_y = HEIGHT / 2, direction = 1;

  char board[WIDTH][HEIGHT] = {0};

  board[ball_x][ball_y] = 'O';

  for (int i = 0; i < HEIGHT; i++)
  {
    for (int j = 0; j < WIDTH; j++)
    {
      printf("%c ", board[j][i]);
    }
    printf("\n");
  }

  while (!board[ball_x][ball_y] || direction == 1)
  {
    switch (direction)
    {
      case 1:
        ball_x++;
        break;
      case 2:
        ball_x--;
        break;
      case 3:
        ball_y++;
        break;
      case 4:
        ball_y--;
        break;
    }

    board[ball_x][ball_y] = 'O';

    for (int i = 0; i < HEIGHT; i++)
    {
      for (int j = 0; j < WIDTH; j++)
      {
        printf("%c ", board[j][i]);
      }
      printf("\n");
    }

    if (board[ball_x][ball_y] != 0)
    {
      direction = 0;
    }
  }

  return 0;
}