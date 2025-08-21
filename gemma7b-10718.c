//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

#define MAX_NUM 50

typedef struct BingoCard
{
    int numbers[MAX_NUM];
    int freeSpaces;
    int bingo;
} BingoCard;

void generateBingoCard(BingoCard *card)
{
    card->freeSpaces = MAX_NUM;
    for (int i = 0; i < MAX_NUM; i++)
    {
        card->numbers[i] = 0;
    }
    card->bingo = 0;
}

void markBingoCard(BingoCard *card, int number)
{
    for (int i = 0; i < MAX_NUM; i++)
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
    // Horizontal win
    for (int i = 0; i < MAX_NUM; i++)
    {
        if (card->numbers[i] == -1 && card->numbers[i + 1] == -1 && card->numbers[i + 2] == -1)
        {
            return 1;
        }
    }

    // Vertical win
    for (int i = 0; i < MAX_NUM; i++)
    {
        if (card->numbers[i] == -1 && card->numbers[i + MAX_NUM] == -1 && card->numbers[i + 2 * MAX_NUM] == -1)
        {
            return 1;
        }
    }

    // Diagonal win
    for (int i = 0; i < MAX_NUM; i++)
    {
        if (card->numbers[i] == -1 && card->numbers[i + MAX_NUM] == -1 && card->numbers[i + 2 * MAX_NUM] == -1)
        {
            return 1;
        }
    }

    return 0;
}

int main()
{
    BingoCard card;
    generateBingoCard(&card);

    // Mark the card
    markBingoCard(&card, 12);
    markBingoCard(&card, 24);
    markBingoCard(&card, 36);

    // Check if the player has won
    if (checkBingo(&card))
    {
        printf("You have won!");
    }
    else
    {
        printf("Sorry, you have not won.");
    }

    return 0;
}