//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_BINGO_CARDS 5
#define MAX_NUM_BALLS 25

typedef struct BingoCard
{
    int numbers[5][5];
    int isBingo;
} BingoCard;

void generateBingoCard(BingoCard *card)
{
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            card->numbers[i][j] = rand() % MAX_NUM_BALLS + 1;
        }
    }
    card->isBingo = 0;
}

void markBingoCard(BingoCard *card, int number)
{
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (card->numbers[i][j] == number)
            {
                card->numbers[i][j] = -1;
            }
        }
    }
    if (card->numbers[0][0] == -1 && card->numbers[0][1] == -1 && card->numbers[0][2] == -1 && card->numbers[0][3] == -1 && card->numbers[0][4] == -1)
    {
        card->isBingo = 1;
    }
}

int main()
{
    BingoCard cards[MAX_NUM_BINGO_CARDS];
    for (int i = 0; i < MAX_NUM_BINGO_CARDS; i++)
    {
        generateBingoCard(&cards[i]);
    }

    int balls[MAX_NUM_BALLS];
    for (int i = 0; i < MAX_NUM_BALLS; i++)
    {
        balls[i] = rand() % MAX_NUM_BALLS + 1;
    }

    for (int i = 0; i < MAX_NUM_BALLS; i++)
    {
        for (int j = 0; j < MAX_NUM_BINGO_CARDS; j++)
        {
            markBingoCard(&cards[j], balls[i]);
        }
    }

    for (int i = 0; i < MAX_NUM_BINGO_CARDS; i++)
    {
        if (cards[i].isBingo)
        {
            printf("Bingo! Card %d\n", i);
        }
    }

    return 0;
}