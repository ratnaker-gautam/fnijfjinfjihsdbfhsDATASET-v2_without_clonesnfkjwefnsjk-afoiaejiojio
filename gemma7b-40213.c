//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

#define BINGO_CARD_SIZE 5
#define NUM_BALLS 10

typedef struct BingoCard
{
    int numbers[BINGO_CARD_SIZE];
    int isWinner;
} BingoCard;

void generateBingoCard(BingoCard *card)
{
    for (int i = 0; i < BINGO_CARD_SIZE; i++)
    {
        card->numbers[i] = rand() % NUM_BALLS + 1;
    }
    card->isWinner = 0;
}

int main()
{
    BingoCard card;
    generateBingoCard(&card);

    // Draw balls
    int drawnBalls[NUM_BALLS];
    for (int i = 0; i < NUM_BALLS; i++)
    {
        drawnBalls[i] = rand() % NUM_BALLS + 1;
    }

    // Check if the card won
    for (int i = 0; i < BINGO_CARD_SIZE; i++)
    {
        if (card.numbers[i] == drawnBalls[i])
        {
            card.isWinner = 1;
        }
    }

    // Print the results
    if (card.isWinner)
    {
        printf("Congratulations! You won!");
    }
    else
    {
        printf("Sorry, you lose.");
    }

    return 0;
}