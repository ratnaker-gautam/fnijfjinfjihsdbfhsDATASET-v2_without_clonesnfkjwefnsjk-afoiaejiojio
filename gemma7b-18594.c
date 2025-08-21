//Gemma-7B DATASET v1.0 Category: Poker Game ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

#define MAX_CARDS 52

int main()
{
    // Create a deck of cards
    int cards[MAX_CARDS] = {0};

    // Deal the cards
    for (int i = 0; i < 5; i++)
    {
        cards[i] = rand() % MAX_CARDS;
    }

    // Show the cards
    for (int i = 0; i < 5; i++)
    {
        switch (cards[i])
        {
            case 0:
                printf("Ace\n");
                break;
            case 1:
                printf("Two\n");
                break;
            case 2:
                printf("Three\n");
                break;
            case 3:
                printf("Four\n");
                break;
            case 4:
                printf("Five\n");
                break;
            case 5:
                printf("Six\n");
                break;
            case 6:
                printf("Seven\n");
                break;
            case 7:
                printf("Eight\n");
                break;
            case 8:
                printf("Nine\n");
                break;
            case 9:
                printf("Ten\n");
                break;
            case 10:
                printf("Jack\n");
                break;
            case 11:
                printf("Queen\n");
                break;
            case 12:
                printf("King\n");
                break;
            default:
                printf("Error\n");
                break;
        }
    }

    return 0;
}