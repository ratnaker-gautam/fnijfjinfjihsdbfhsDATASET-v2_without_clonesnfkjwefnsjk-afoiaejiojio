//Falcon2-11B DATASET v1.0 Category: Dice Roller ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to roll the dice
int rollDice(int sides)
{
    srand(time(NULL)); // Seed the random number generator
    int dice = rand() % sides + 1;
    return dice;
}

// Function to print the rolled dice
void printDice(int dice)
{
    if (dice == 1)
    {
        printf("One.\n");
    }
    else if (dice == 2)
    {
        printf("Two.\n");
    }
    else if (dice == 3)
    {
        printf("Three.\n");
    }
    else if (dice == 4)
    {
        printf("Four.\n");
    }
    else if (dice == 5)
    {
        printf("Five.\n");
    }
    else if (dice == 6)
    {
        printf("Six.\n");
    }
    else
    {
        printf("Invalid dice roll.\n");
    }
}

// Main function
int main()
{
    int sides = 6; // Default number of sides on a dice
    printf("Rolling a %d sided dice...\n", sides);
    int dice = rollDice(sides);
    printDice(dice);
    return 0;
}