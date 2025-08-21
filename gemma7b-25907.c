//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>

#define LEFT 0
#define RIGHT 1

int main()
{
  int x, y, score_p1 = 0, score_p2 = 0, direction = RIGHT, ball_x = 10, ball_y = 20, speed_x = 1, speed_y = 1;

  system("clear");

  printf("Paranoiac Pong!");

  while (score_p1 < 5 && score_p2 < 5)
  {
    // Update ball position
    ball_x += speed_x;
    ball_y += speed_y;

    // Check if ball has reached a border
    if (ball_x < 0 || ball_x > 80)
    {
      direction = LEFT;
    }
    if (ball_y < 0 || ball_y > 24)
    {
      speed_y *= -1;
    }

    // AI opponent move
    if (ball_x > 40)
    {
      direction = LEFT;
    }

    // Draw the game
    printf("__________________\n");
    for (x = 0; x < 80; x++)
    {
      for (y = 0; y < 24; y++)
      {
        if (x == ball_x && y == ball_y)
        {
          printf("O ");
        }
        else if (x == 0 && y == 0)
        {
          printf("P1 ");
        }
        else if (x == 79 && y == 0)
        {
          printf("P2 ");
        }
        else
        {
          printf(". ");
        }
      }
      printf("\n");
    }

    // Check if the ball has hit a paddle
    if (ball_x >= 0 && ball_x <= 10 && ball_y == 0)
    {
      speed_x *= -1;
      score_p1++;
    }
    if (ball_x >= 70 && ball_x <= 80 && ball_y == 0)
    {
      speed_x *= -1;
      score_p2++;
    }

    // Pause the game
    system("pause");
  }

  // End of game
  printf("Game Over!");

  return 0;
}