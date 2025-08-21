//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: Sherlock Holmes
// The Adventure of the Baker Street Irregulars
#include <stdio.h>

int main()
{
    // Characters
    int mr_watson = 10;
    int Sherlock = 12;
    int dr_johnstone = 8;
    int Mrs_Hudson = 9;

    // Location
    int current_location = 0;

    // Game Loop
    while (mr_watson)
    {
        // Display options
        printf("1. Examine the scene.\n");
        printf("2. Interview a suspect.\n");
        printf("3. Analyze clues.\n");

        // Get user input
        int choice = getchar();

        // Process choice
        switch (choice)
        {
            case 1:
                // Examine the scene
                printf("You examine the scene carefully, noting the layout of the room and the suspicious items.\n");
                break;
            case 2:
                // Interview a suspect
                printf("You question the suspect, gleaning information and clues.\n");
                break;
            case 3:
                // Analyze clues
                printf("You analyze the clues you have collected, piecing together the events of the crime.\n");
                break;
            default:
                printf("Invalid input.\n");
                break;
        }

        // Move to the next location
        current_location++;

        // Check if the case is solved
        if (current_location == 5)
        {
            printf("Congratulations, you have solved the case!\n");
            break;
        }
    }

    return 0;
}