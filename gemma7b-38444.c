//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 99

typedef struct BingoCard
{
    int numbers[5][5];
    int freeSpaces[25];
    int bingoNumber;
} BingoCard;

BingoCard createBingoCard()
{
    BingoCard card;

    card.bingoNumber = 0;
    for (int r = 0; r < 5; r++)
    {
        for (int c = 0; c < 5; c++)
        {
            card.numbers[r][c] = 0;
        }
    }

    for (int i = 0; i < 25; i++)
    {
        card.freeSpaces[i] = 1;
    }

    return card;
}

void drawNumbers(BingoCard *card)
{
    int drawnNumbers[MAX_NUM];
    int i = 0;

    srand(time(NULL));

    while (i < 10)
    {
        int number = rand() % MAX_NUM;

        if (!drawnNumbers[number])
        {
            drawnNumbers[number] = 1;
            card->numbers[rand() % 5][rand() % 5] = number;
            i++;
        }
    }
}

int main()
{
    BingoCard card = createBingoCard();
    drawNumbers(&card);

    return 0;
}