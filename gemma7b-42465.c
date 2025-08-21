//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>

#define MAX_NUM 10

typedef struct BingoCard
{
    int numbers[MAX_NUM];
    int freeSpace;
} BingoCard;

void generateBingoCard(BingoCard *card)
{
    for (int i = 0; i < MAX_NUM; i++)
    {
        card->numbers[i] = rand() % MAX_NUM + 1;
    }
    card->freeSpace = rand() % MAX_NUM + 1;
}

void checkBingo(BingoCard *card, int number)
{
    for (int i = 0; i < MAX_NUM; i++)
    {
        if (card->numbers[i] == number)
        {
            card->numbers[i] = -1;
        }
    }

    if (card->freeSpace == -1)
    {
        printf("Bingo!\n");
    }
}

int main()
{
    BingoCard card;
    generateBingoCard(&card);

    // Simulate draw of numbers
    for (int i = 0; i < 10; i++)
    {
        int number = rand() % MAX_NUM + 1;
        checkBingo(&card, number);
    }

    return 0;
}