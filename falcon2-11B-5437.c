//Falcon2-11B DATASET v1.0 Category: Memory Game ; Style: calm
#include<stdio.h>
#include<stdlib.h>

// Function to initialize cards
void initCards(int cards[], int n)
{
    for (int i = 0; i < n; i++)
        cards[i] = i+1;
}

// Function to display cards
void displayCards(int cards[], int n)
{
    for (int i = 0; i < n; i++)
        printf("Card %d: %d\n", i+1, cards[i]);
}

// Function to check if two cards are matching
int isMatching(int cards1[], int cards2[], int n)
{
    for (int i = 0; i < n; i++)
        if (cards1[i]!= cards2[i])
            return 0;
    return 1;
}

// Function to play the game
void playGame(int cards1[], int cards2[], int n)
{
    int count = 0;
    int turn = 0;

    while (count < n) {
        printf("Turn %d: ", turn+1);
        displayCards(cards1, n);
        displayCards(cards2, n);
        printf("\n");

        int match = isMatching(cards1, cards2, n);

        if (match)
            count++;
        else
            printf("Wrong!\n");

        turn = (turn + 1) % 2;
    }
    printf("You won!\n");
}

int main()
{
    int cards1[10] = {2, 4, 6, 8, 10, 11, 13, 15, 17, 19};
    int cards2[10] = {1, 3, 5, 7, 9, 12, 14, 16, 18, 20};
    int n = 10;

    initCards(cards1, n);
    initCards(cards2, n);

    playGame(cards1, cards2, n);

    return 0;
}