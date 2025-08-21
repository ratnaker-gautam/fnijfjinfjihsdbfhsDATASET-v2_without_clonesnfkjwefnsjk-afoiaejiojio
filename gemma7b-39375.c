//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void play_haunted_house(void)
{
    // Setting the seed for random number generator
    srand(time(NULL));

    // Creating a random number between 1 and 10 to determine the location of the ghosts
    int location = rand() % 10 + 1;

    // Displaying the haunted house menu
    printf("Welcome to the Haunted House Simulator!\n");
    printf("Please select an option:\n");
    printf("1. Enter the house\n");
    printf("2. Exit\n");

    // Getting the user input
    int choice = scanf("Enter your choice: ");

    // Checking if the user wants to enter the house
    if (choice == 1)
    {
        // Simulating the haunted house experience
        printf("You have entered the haunted house.\n");
        printf("Please move slowly and cautiously.\n");

        // Creating a random sound effect
        int sound = rand() % 3;

        // Playing the sound effect
        switch (sound)
        {
            case 0:
                printf("A creepy moan.\n");
                break;
            case 1:
                printf("A ghostly whisper.\n");
                break;
            case 2:
                printf("A bloodcurdling scream.\n");
                break;
        }

        // Displaying a message
        printf("You have escaped the haunted house.\n");
    }
    // Exit the program
    else if (choice == 2)
    {
        printf("Thank you for playing the Haunted House Simulator.\n");
        exit(0);
    }
    else
    {
        printf("Invalid input.\n");
    }
}

int main(void)
{
    play_haunted_house();

    return 0;
}