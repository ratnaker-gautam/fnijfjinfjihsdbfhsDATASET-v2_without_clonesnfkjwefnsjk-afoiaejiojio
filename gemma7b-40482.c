//Gemma-7B DATASET v1.0 Category: Dice Roller ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROLL 20

int main()
{
    int roll_num = 0;
    int total_roll = 0;
    int result = 0;

    printf("Welcome, traveler, to the realm of the rolling die.\n");

    while (roll_num < MAX_ROLL)
    {
        int roll = rand() % 6 + 1;
        total_roll += roll;
        roll_num++;

        switch (roll)
        {
            case 1:
                printf("You rolled a 1, beware of danger.\n");
                break;
            case 2:
                printf("You rolled a 2, prepare for trouble.\n");
                break;
            case 3:
                printf("You rolled a 3, prepare for a fight.\n");
                break;
            case 4:
                printf("You rolled a 4, luck is on your side.\n");
                break;
            case 5:
                printf("You rolled a 5, rejoice!\n");
                break;
            case 6:
                printf("You rolled a 6, fate is sealed.\n");
                break;
        }
    }

    printf("Your total roll is: %d\n", total_roll);

    if (total_roll >= 10)
    {
        printf("You have won, traveler!\n");
    }
    else
    {
        printf("You have lost, traveler.\n");
    }

    return 0;
}