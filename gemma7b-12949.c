//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 10
#define MAX_ROUNDS 5

int main()
{
  int round = 0, i, j, num, bingo_card[MAX_NUM][MAX_NUM] = {0}, winning_card[MAX_NUM][MAX_NUM] = {0};
  time_t t;
  srand(time(NULL));

  // Create a bingo card
  for (i = 0; i < MAX_NUM; i++)
  {
    for (j = 0; j < MAX_NUM; j++)
    {
      bingo_card[i][j] = rand() % MAX_NUM + 1;
    }
  }

  // Simulate rounds
  while (round < MAX_ROUNDS)
  {
    // Generate the numbers for this round
    for (i = 0; i < MAX_NUM; i++)
    {
      num = rand() % MAX_NUM + 1;
      // Mark the numbers that are called
      for (j = 0; j < MAX_NUM; j++)
      {
        if (bingo_card[i][j] == num)
        {
          bingo_card[i][j] = -1;
        }
      }
    }

    // Check if anyone has won
    for (i = 0; i < MAX_NUM; i++)
    {
      for (j = 0; j < MAX_NUM; j++)
      {
        if (bingo_card[i][j] == -1)
        {
          winning_card[i][j] = 1;
        }
      }
    }

    // Print the winning card
    printf("Round %d:\n", round);
    for (i = 0; i < MAX_NUM; i++)
    {
      for (j = 0; j < MAX_NUM; j++)
      {
        printf("%d ", winning_card[i][j]);
      }
      printf("\n");
    }

    round++;
  }

  return 0;
}