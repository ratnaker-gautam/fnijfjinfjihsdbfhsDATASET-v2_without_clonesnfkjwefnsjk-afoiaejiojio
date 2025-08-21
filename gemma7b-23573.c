//Gemma-7B DATASET v1.0 Category: Dice Roller ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int seed, roll, face, number, result, i, x;

    // Generate a random seed
    seed = time(NULL);
    srand(seed);

    // Number of rolls
    number = 3;

    // Roll the dice
    for (i = 0; i < number; i++)
    {
        roll = rand() % 6 + 1;
        face = roll;

        // Print the result
        printf("Roll %d: ", i + 1);
        switch (face)
        {
            case 1:
                printf("Face: One\n");
                break;
            case 2:
                printf("Face: Two\n");
                break;
            case 3:
                printf("Face: Three\n");
                break;
            case 4:
                printf("Face: Four\n");
                break;
            case 5:
                printf("Face: Five\n");
                break;
            case 6:
                printf("Face: Six\n");
                break;
        }

        // Calculate the result
        result = roll;

        // Print the result
        printf("Result: %d\n", result);
    }

    // Exit
    return 0;
}