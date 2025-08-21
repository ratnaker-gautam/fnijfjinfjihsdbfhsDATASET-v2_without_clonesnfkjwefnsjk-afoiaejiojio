//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

#define NUM_ROWS 5
#define NUM_COLS 5

typedef struct BingoCard
{
  int numbers[NUM_ROWS][NUM_COLS];
  int marked[NUM_ROWS][NUM_COLS];
  int wins;
} BingoCard;

void initializeBingoCard(BingoCard *card)
{
  for (int r = 0; r < NUM_ROWS; r++)
  {
    for (int c = 0; c < NUM_COLS; c++)
    {
      card->numbers[r][c] = 0;
      card->marked[r][c] = 0;
    }
  }
  card->wins = 0;
}

void markBingoCard(BingoCard *card, int number)
{
  for (int r = 0; r < NUM_ROWS; r++)
  {
    for (int c = 0; c < NUM_COLS; c++)
    {
      if (card->numbers[r][c] == number && card->marked[r][c] == 0)
      {
        card->marked[r][c] = 1;
      }
    }
  }
}

int checkBingoCard(BingoCard *card)
{
  // Check rows
  for (int r = 0; r < NUM_ROWS; r++)
  {
    if (card->marked[r][0] && card->marked[r][1] && card->marked[r][2] && card->marked[r][3] && card->marked[r][4] == 1)
    {
      return 1;
    }
  }

  // Check columns
  for (int c = 0; c < NUM_COLS; c++)
  {
    if (card->marked[0][c] && card->marked[1][c] && card->marked[2][c] && card->marked[3][c] && card->marked[4][c] == 1)
    {
      return 1;
    }
  }

  // Check diagonals
  if (card->marked[0][0] && card->marked[1][1] && card->marked[2][2] && card->marked[3][3] && card->marked[4][4] == 1)
  {
    return 1;
  }

  return 0;
}

int main()
{
  BingoCard card;
  initializeBingoCard(&card);

  // Simulate drawing numbers
  for (int i = 0; i < 20; i++)
  {
    int number = rand() % 25 + 1;
    markBingoCard(&card, number);

    if (checkBingoCard(&card))
    {
      card.wins++;
      printf("Bingo! You have won %d times!\n", card.wins);
    }
  }

  return 0;
}