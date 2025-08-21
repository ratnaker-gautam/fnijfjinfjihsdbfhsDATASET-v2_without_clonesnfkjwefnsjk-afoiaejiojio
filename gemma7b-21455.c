//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define BALL_NUMBER 24

typedef struct BingoCard
{
    int numbers[BINGO_SIZE];
    int marked[BINGO_SIZE];
    int win_status;
} BingoCard;

void initializeBingoCard(BingoCard *card)
{
    for (int i = 0; i < BINGO_SIZE; i++)
    {
        card->numbers[i] = 0;
        card->marked[i] = 0;
    }
    card->win_status = 0;
}

void generateBingoNumbers(BingoCard *card)
{
    for (int i = 0; i < BALL_NUMBER; i++)
    {
        int number = rand() % BINGO_SIZE + 1;
        if (card->numbers[number] == 0)
        {
            card->numbers[number] = 1;
        }
    }
}

int checkBingo(BingoCard *card)
{
    for (int i = 0; i < BINGO_SIZE; i++)
    {
        if (card->marked[i] == 0 && card->numbers[i] == 1)
        {
            return 0;
        }
    }

    return 1;
}

int main()
{
    BingoCard card;
    initializeBingoCard(&card);
    generateBingoNumbers(&card);

    if (checkBingo(&card))
    {
        printf("You win!\n");
    }
    else
    {
        printf("Sorry, you lose.\n");
    }

    return 0;
}