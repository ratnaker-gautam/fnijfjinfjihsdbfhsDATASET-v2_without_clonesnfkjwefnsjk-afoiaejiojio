//Falcon2-11B DATASET v1.0 Category: Memory Game ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to display cards
void displayCards(int cards[][2], int size)
{
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            printf("%d ", cards[i][j]);
        }
        printf("\n");
    }
}

// Function to shuffle cards
void shuffleCards(int cards[][2], int size)
{
    int rnd, temp;
    srand(time(NULL));
    for (int i = size - 1; i > 0; i--)
    {
        rnd = rand() % (i + 1);
        temp = cards[i][0];
        cards[i][0] = cards[rnd][0];
        cards[rnd][0] = temp;
        temp = cards[i][1];
        cards[i][1] = cards[rnd][1];
        cards[rnd][1] = temp;
    }
}

// Function to check if cards match
int checkMatch(int cards[][2], int size)
{
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            if (cards[i][0] == cards[j][0] && cards[i][1] == cards[j][1])
            {
                return 1;
            }
        }
    }
    return 0;
}

// Function to play the game
void playGame(int cards[][2], int size)
{
    int turns = 0;
    while (checkMatch(cards, size) == 0)
    {
        turns++;
        printf("Turns used: %d\n", turns);
        displayCards(cards, size);
        printf("\n");
        int choice1 = 0;
        int choice2 = 0;
        printf("Select two cards:\n");
        scanf("%d %d", &choice1, &choice2);
        if (choice1 >= size || choice2 >= size)
        {
            printf("Invalid choice.\n");
        }
        else
        {
            if (cards[choice1][0] == cards[choice2][0] && cards[choice1][1] == cards[choice2][1])
            {
                printf("Match!\n");
            }
            else
            {
                printf("No match.\n");
                cards[choice1][0] = 0;
                cards[choice1][1] = 0;
                cards[choice2][0] = 0;
                cards[choice2][1] = 0;
            }
        }
    }
    printf("You won!\n");
}

// Main function
int main()
{
    int cards[][2] = { {1, 2}, {3, 4}, {5, 6}, {7, 8}, {9, 10} };
    int size = 5;
    shuffleCards(cards, size);
    playGame(cards, size);
    return 0;
}