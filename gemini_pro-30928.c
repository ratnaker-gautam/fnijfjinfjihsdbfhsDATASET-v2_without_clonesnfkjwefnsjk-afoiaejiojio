//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Declare the bingo card
int bingoCard[5][5];

// Declare the bingo numbers
int bingoNumbers[75];

// Declare the bingo caller
int bingoCaller;

// Declare the bingo winner
int bingoWinner;

// Initialize the bingo card
void initBingoCard()
{
  for (int i = 0; i < 5; i++)
  {
    for (int j = 0; j < 5; j++)
    {
      bingoCard[i][j] = 0;
    }
  }
}

// Initialize the bingo numbers
void initBingoNumbers()
{
  for (int i = 0; i < 75; i++)
  {
    bingoNumbers[i] = i + 1;
  }
}

// Initialize the bingo caller
void initBingoCaller()
{
  bingoCaller = 0;
}

// Initialize the bingo winner
void initBingoWinner()
{
  bingoWinner = 0;
}

// Print the bingo card
void printBingoCard()
{
  printf("Your bingo card:\n");
  for (int i = 0; i < 5; i++)
  {
    for (int j = 0; j < 5; j++)
    {
      printf("%d ", bingoCard[i][j]);
    }
    printf("\n");
  }
}

// Print the bingo numbers
void printBingoNumbers()
{
  printf("The bingo numbers:\n");
  for (int i = 0; i < 75; i++)
  {
    printf("%d ", bingoNumbers[i]);
  }
  printf("\n");
}

// Print the bingo caller
void printBingoCaller()
{
  printf("The bingo caller: %d\n", bingoCaller);
}

// Print the bingo winner
void printBingoWinner()
{
  printf("The bingo winner: %d\n", bingoWinner);
}

// Check if the bingo card has a bingo
int checkBingoCard()
{
  // Check the rows
  for (int i = 0; i < 5; i++)
  {
    int count = 0;
    for (int j = 0; j < 5; j++)
    {
      if (bingoCard[i][j] == bingoCaller)
      {
        count++;
      }
    }
    if (count == 5)
    {
      return 1;
    }
  }

  // Check the columns
  for (int i = 0; i < 5; i++)
  {
    int count = 0;
    for (int j = 0; j < 5; j++)
    {
      if (bingoCard[j][i] == bingoCaller)
      {
        count++;
      }
    }
    if (count == 5)
    {
      return 1;
    }
  }

  // Check the diagonals
  int count1 = 0;
  for (int i = 0; i < 5; i++)
  {
    if (bingoCard[i][i] == bingoCaller)
    {
      count1++;
    }
  }
  if (count1 == 5)
  {
    return 1;
  }

  int count2 = 0;
  for (int i = 0; i < 5; i++)
  {
    if (bingoCard[i][4 - i] == bingoCaller)
    {
      count2++;
    }
  }
  if (count2 == 5)
  {
    return 1;
  }

  // No bingo
  return 0;
}

// Play the bingo game
void playBingo()
{
  // Initialize the game
  initBingoCard();
  initBingoNumbers();
  initBingoCaller();
  initBingoWinner();

  // Print the welcome message
  printf("Welcome to the bingo game!\n");

  // Print the bingo card
  printBingoCard();

  // Print the bingo numbers
  printBingoNumbers();

  // Play the game
  while (bingoWinner == 0)
  {
    // Call a new number
    bingoCaller = bingoNumbers[rand() % 75];

    // Print the bingo caller
    printBingoCaller();

    // Check if the bingo card has a bingo
    if (checkBingoCard())
    {
      // The player has won!
      bingoWinner = 1;
    }
  }

  // Print the bingo winner
  printBingoWinner();
}

// The main function
int main()
{
  // Play the bingo game
  playBingo();

  return 0;
}