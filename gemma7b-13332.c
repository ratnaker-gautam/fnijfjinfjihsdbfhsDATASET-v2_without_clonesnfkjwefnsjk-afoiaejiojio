//Gemma-7B DATASET v1.0 Category: Poker Game ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void deal_cards(int **cards, int num_cards);
void show_cards(int **cards, int num_cards);

int main()
{
    int **cards = NULL;
    int num_cards = 0;

    // Allocate memory for the cards
    cards = malloc(num_cards * sizeof(int *));
    for (int i = 0; i < num_cards; i++)
    {
        cards[i] = malloc(5 * sizeof(int));
    }

    // Deal the cards
    deal_cards(cards, num_cards);

    // Show the cards
    show_cards(cards, num_cards);

    // Free the memory
    for (int i = 0; i < num_cards; i++)
    {
        free(cards[i]);
    }
    free(cards);

    return 0;
}

void deal_cards(int **cards, int num_cards)
{
    // Shuffle the cards
    srand(time(NULL));
    for (int i = 0; i < num_cards; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            cards[i][j] = rand() % 13 + 1;
        }
    }
}

void show_cards(int **cards, int num_cards)
{
    for (int i = 0; i < num_cards; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            printf("%d ", cards[i][j]);
        }
        printf("\n");
    }
}