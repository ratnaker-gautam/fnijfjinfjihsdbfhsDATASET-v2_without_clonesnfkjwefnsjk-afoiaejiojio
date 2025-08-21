//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

#define MAX_NUM 20

typedef struct BingoCard
{
    int numbers[MAX_NUM];
    int freeSpace;
    int wins;
} BingoCard;

void initializeBingoCard(BingoCard *card)
{
    card->freeSpace = MAX_NUM;
    card->wins = 0;
    for (int i = 0; i < MAX_NUM; i++)
    {
        card->numbers[i] = 0;
    }
}

void markBingoCard(BingoCard *card, int number)
{
    for (int i = 0; i < MAX_NUM; i++)
    {
        if (card->numbers[i] == number)
        {
            card->numbers[i] = -1;
            card->freeSpace--;
        }
    }
}

int hasWonBingo(BingoCard *card)
{
    // Check rows
    for (int i = 0; i < MAX_NUM; i++)
    {
        if (card->numbers[i] == -1)
        {
            if (i % 5 == 0)
            {
                return 1;
            }
        }
    }

    // Check columns
    for (int i = 0; i < 5; i++)
    {
        if (card->numbers[i] == -1)
        {
            int columnWins = 0;
            for (int j = 0; j < MAX_NUM; j++)
            {
                if (card->numbers[j] == i)
                {
                    columnWins++;
                }
            }

            if (columnWins == 5)
            {
                return 1;
            }
        }
    }

    // Check diagonals
    if (card->numbers[0] == -1 && card->numbers[6] == -1)
    {
        return 1;
    }
    if (card->numbers[1] == -1 && card->numbers[7] == -1)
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
        int number = rand() % MAX_NUM;
        markBingoCard(&card, number);

        if (hasWonBingo(&card))
        {
            printf("You won!\n");
            card.wins++;
        }
    }

    printf("Your total wins: %d\n", card.wins);

    return 0;
}