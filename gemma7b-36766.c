//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 9

typedef struct BingoCard
{
    int numbers[MAX_NUM];
    int marked[MAX_NUM];
} BingoCard;

void generateBingoCard(BingoCard *card)
{
    time_t t;
    srand(t);

    for (int i = 0; i < MAX_NUM; i++)
    {
        card->numbers[i] = rand() % MAX_NUM + 1;
    }

    for (int i = 0; i < MAX_NUM; i++)
    {
        card->marked[i] = 0;
    }
}

void markBingoCard(BingoCard *card, int number)
{
    for (int i = 0; i < MAX_NUM; i++)
    {
        if (card->numbers[i] == number)
        {
            card->marked[i] = 1;
        }
    }
}

int checkBingo(BingoCard *card)
{
    for (int i = 0; i < MAX_NUM; i++)
    {
        if (card->marked[i] == 0)
        {
            return 0;
        }
    }

    return 1;
}

int main()
{
    BingoCard card;
    generateBingoCard(&card);

    markBingoCard(&card, 4);
    markBingoCard(&card, 6);
    markBingoCard(&card, 2);
    markBingoCard(&card, 8);

    if (checkBingo(&card))
    {
        printf("Bingo!");
    }

    return 0;
}