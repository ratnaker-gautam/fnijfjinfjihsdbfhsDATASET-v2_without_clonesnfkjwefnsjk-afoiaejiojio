//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: complete
#include <stdio.h>
#include <stdlib.h>

void main()
{
  system("clear");
  printf("#################################################\n");
  printf("           WELCOME TO THE ASCII GAME OF TRICKS\n");
  printf("#################################################\n");

  int x = 0, y = 0, z = 0, choice = 0;
  char board[8][8] = {{0, 0, 0, 0, 0, 0, 0, 0},
                            {0, 0, 0, 0, 0, 0, 0, 0},
                            {0, 0, 0, 0, 0, 0, 0, 0},
                            {0, 0, 0, 0, 0, 0, 0, 0},
                            {0, 0, 0, 0, 0, 0, 0, 0},
                            {0, 0, 0, 0, 0, 0, 0, 0},
                            {0, 0, 0, 0, 0, 0, 0, 0},
                            {0, 0, 0, 0, 0, 0, 0, 0}
  };

  while (1)
  {
    system("clear");
    printf("#################################################\n");
    printf("           WELCOME TO THE ASCII GAME OF TRICKS\n");
    printf("#################################################\n");

    printf("CURRENT BOARD:\n");
    for (int i = 0; i < 8; i++)
    {
      for (int j = 0; j < 8; j++)
      {
        printf("%c ", board[i][j]);
      }
      printf("\n");
    }

    printf("Enter your move (x, y): ");
    scanf("%d %d", &x, &y);

    if (board[x][y] != 0)
    {
      printf("That move is not valid. Please try again.\n");
    }
    else
    {
      board[x][y] = 1;
      z = 1;
    }

    if (z == 1)
    {
      printf("Congratulations! You won the game!\n");
      break;
    }

    if (board[0][0] == 1 || board[0][7] == 1 || board[7][0] == 1 || board[7][7] == 1)
    {
      printf("Game Over! You lose.\n");
      break;
    }
  }

  return 0;
}