//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BINGO_CARD 5

typedef struct BingoCard
{
    int numbers[MAX_BINGO_CARD];
    int freeSpaces;
    int isWinner;
} BingoCard;

void initializeBingoCard(BingoCard *card)
{
    card->freeSpaces = MAX_BINGO_CARD;
    card->isWinner = 0;
    for (int i = 0; i < MAX_BINGO_CARD; i++)
    {
        card->numbers[i] = 0;
    }
}

int generateBingoNumber()
{
    return rand() % MAX_BINGO_CARD + 1;
}

void markBingoCard(BingoCard *card, int number)
{
    for (int i = 0; i < MAX_BINGO_CARD; i++)
    {
        if (card->numbers[i] == number)
        {
            card->numbers[i] = -1;
            card->freeSpaces--;
        }
    }
}

int checkBingo(BingoCard *card)
{
    // Check rows
    for (int i = 0; i < MAX_BINGO_CARD; i++)
    {
        if (card->numbers[i] == -1)
        {
            if (i == 0)
            {
                return 1;
            }
            else if (i == MAX_BINGO_CARD - 1)
            {
                return 1;
            }
        }
    }

    // Check columns
    for (int j = 0; j < MAX_BINGO_CARD; j++)
    {
        int isWinner = 1;
        for (int i = 0; i < MAX_BINGO_CARD; i++)
        {
            if (card->numbers[i] != -1 && card->numbers[i] != j)
            {
                isWinner = 0;
            }
        }

        if (isWinner)
        {
            return 1;
        }
    }

    // Check diagonals
    if (card->numbers[0] == -1 && card->numbers[2] == -1 && card->numbers[4] == -1)
    {
        return 1;
    }
    else if (card->numbers[1] == -1 && card->numbers[3] == -1 && card->numbers[5] == -1)
    {
        return 1;
    }

    return 0;
}

int main()
{
    BingoCard card;
    initializeBingoCard(&card);

    for (int i = 0; i < 20; i++)
    {
        markBingoCard(&card, generateBingoNumber());
    }

    if (checkBingo(&card))
    {
        printf("Congratulations! You won!");
    }
    else
    {
        printf("Sorry, you lose.");
    }

    return 0;
}