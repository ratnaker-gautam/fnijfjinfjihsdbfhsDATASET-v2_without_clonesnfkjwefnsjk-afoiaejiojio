//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

int main()
{
    // Initialize the random number generator
    srand(time(NULL));

    // Define the number of dice and the number of sides per die
    int num_dice = 2;
    int num_sides = 6;

    // Create an array to store the dice rolls
    int rolls[num_dice];

    // Roll the dice and store the results in the array
    for (int i = 0; i < num_dice; i++)
    {
        rolls[i] = rand() % num_sides + 1;
    }

    // Calculate the mean and standard deviation of the dice rolls
    double mean = 0.0;
    for (int i = 0; i < num_dice; i++)
    {
        mean += rolls[i];
    }
    mean /= num_dice;

    double stddev = 0.0;
    for (int i = 0; i < num_dice; i++)
    {
        stddev += pow(rolls[i] - mean, 2);
    }
    stddev = sqrt(stddev / (num_dice - 1));

    // Print the dice rolls, the mean, and the standard deviation
    printf("Dice rolls:\n");
    for (int i = 0; i < num_dice; i++)
    {
        printf("%d ", rolls[i]);
    }
    printf("\n");

    printf("Mean: %.2f\n", mean);
    printf("Standard deviation: %.2f\n", stddev);

    return 0;
}