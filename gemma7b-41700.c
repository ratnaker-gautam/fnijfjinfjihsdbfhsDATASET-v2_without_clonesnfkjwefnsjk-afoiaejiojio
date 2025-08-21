//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

#define MAX_BINGO_CARD_SIZE 5
#define MAX_NUMBER_OF_BALLS 20

typedef struct BingoCard
{
    int numbers[MAX_BINGO_CARD_SIZE][MAX_BINGO_CARD_SIZE];
    int wins;
} BingoCard;

void generateBingoCard(BingoCard *card)
{
    for (int i = 0; i < MAX_BINGO_CARD_SIZE; i++)
    {
        for (int j = 0; j < MAX_BINGO_CARD_SIZE; j++)
        {
            card->numbers[i][j] = rand() % MAX_NUMBER_OF_BALLS + 1;
        }
    }
}

void checkBingo(BingoCard *card, int ball)
{
    for (int i = 0; i < MAX_BINGO_CARD_SIZE; i++)
    {
        for (int j = 0; j < MAX_BINGO_CARD_SIZE; j++)
        {
            if (card->numbers[i][j] == ball)
            {
                card->numbers[i][j] = -1;
            }
        }
    }

    if (card->wins == 0)
    {
        for (int i = 0; i < MAX_BINGO_CARD_SIZE; i++)
        {
            for (int j = 0; j < MAX_BINGO_CARD_SIZE; j++)
            {
                if (card->numbers[i][j] != -1)
                {
                    return;
                }
            }
        }

        card->wins++;
    }
}

int main()
{
    BingoCard card;
    generateBingoCard(&card);

    // Simulate drawing balls
    for (int i = 0; i < MAX_NUMBER_OF_BALLS; i++)
    {
        int ball = rand() % MAX_NUMBER_OF_BALLS + 1;
        checkBingo(&card, ball);
    }

    printf("Number of wins: %d\n", card.wins);

    return 0;
}