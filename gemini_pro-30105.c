//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: Dennis Ritchie
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct card
{
    int suit;
    int rank;
} card;

typedef struct hand
{
    card cards[5];
    int rank;
    int suit;
} hand;

int compare_hands(hand *h1, hand *h2)
{
    if (h1->rank > h2->rank)
    {
        return 1;
    }
    else if (h1->rank < h2->rank)
    {
        return -1;
    }
    else
    {
        if (h1->suit > h2->suit)
        {
            return 1;
        }
        else if (h1->suit < h2->suit)
        {
            return -1;
        }
        else
        {
            return 0;
        }
    }
}

int main(void)
{
    hand h1, h2;

    h1.cards[0].suit = 0;
    h1.cards[0].rank = 13;
    h1.cards[1].suit = 1;
    h1.cards[1].rank = 12;
    h1.cards[2].suit = 2;
    h1.cards[2].rank = 11;
    h1.cards[3].suit = 3;
    h1.cards[3].rank = 10;
    h1.cards[4].suit = 0;
    h1.cards[4].rank = 9;

    h2.cards[0].suit = 1;
    h2.cards[0].rank = 13;
    h2.cards[1].suit = 2;
    h2.cards[1].rank = 12;
    h2.cards[2].suit = 3;
    h2.cards[2].rank = 11;
    h2.cards[3].suit = 0;
    h2.cards[3].rank = 10;
    h2.cards[4].suit = 1;
    h2.cards[4].rank = 9;

    int result = compare_hands(&h1, &h2);

    if (result == 1)
    {
        printf("Player 1 wins!\n");
    }
    else if (result == -1)
    {
        printf("Player 2 wins!\n");
    }
    else
    {
        printf("Tie!\n");
    }

    return 0;
}