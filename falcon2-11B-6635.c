//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: systematic
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

int main()
{
  // seed random number generator
  srand(time(NULL));

  // define number of rows and columns for the Bingo card
  int rows = 5;
  int cols = 5;

  // initialize Bingo card with all "X"s
  int card[rows][cols];
  for(int i=0; i<rows; i++)
  {
    for(int j=0; j<cols; j++)
    {
      card[i][j] = 'X';
    }
  }

  // generate random numbers
  for(int i=0; i<rows; i++)
  {
    for(int j=0; j<cols; j++)
    {
      int num = rand() % 25 + 1;
      card[i][j] = num;
    }
  }

  // print the Bingo card
  printf("Bingo Card:\n");
  for(int i=0; i<rows; i++)
  {
    for(int j=0; j<cols; j++)
    {
      printf("%d ", card[i][j]);
    }
    printf("\n");
  }

  // check if there is a winner
  int sum = 0;
  for(int i=0; i<rows; i++)
  {
    for(int j=0; j<cols; j++)
    {
      if(card[i][j] == 1)
      {
        sum += card[i][j];
      }
    }
  }

  if(sum == 5)
  {
    printf("Congratulations! You win!\n");
  }
  else
  {
    printf("Sorry, no Bingo this time.\n");
  }

  return 0;
}