//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100
#define MAX_OPTIONS 5

void printWelcome() {
    printf("Welcome to the Tranquil Forest Adventure!\n");
    printf("In this serene setting, you will explore lush greenery,\n");
    printf("discover hidden paths, and encounter wondrous creatures.\n");
    printf("Your journey begins now. Choose wisely and enjoy your adventure.\n\n");
}

void printInstructions() {
    printf("You can navigate your adventure by typing options or commands.\n");
    printf("Available actions are READ, GO, and LOOK.\n");
    printf("Type QUIT at any time to exit the game.\n\n");
}

void exploreForest() {
    printf("You stand at the edge of a tranquil forest.\n");
    printf("The gentle sounds of nature surround you as sunlight filters through the leaves.\n");

    char input[MAX_INPUT];
    int pathChoice = 0;

    while(1) {
        printf("\nYou can see paths leading deeper into the forest.\n");
        printf("What would you like to do? (Type 'LOOK' to see your options)\n");
        printf("> ");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcasecmp(input, "LOOK") == 0) {
            printf("You can choose from the following paths:\n");
            printf("1. The Path of Flowers\n");
            printf("2. The Whispering Stream\n");
            printf("3. The Ancient Oak\n");
            printf("Please enter the number of your choice:\n");
            printf("> ");
            fgets(input, MAX_INPUT, stdin);
            pathChoice = atoi(input);
            
            if (pathChoice < 1 || pathChoice > 3) {
                printf("That's not a valid option. Please choose again.\n");
                continue;
            }
        }
        else if (strcasecmp(input, "QUIT") == 0) {
            printf("Thank you for exploring the Tranquil Forest. Until next time.\n");
            break;
        }
        else {
            printf("I didn't understand that command. Please type 'LOOK' or 'QUIT'.\n");
            continue;
        }

        switch (pathChoice) {
            case 1:
                printf("You walk along the path lined with vibrant flowers.\n");
                printf("The air is filled with their sweet fragrance, bringing you a sense of peace.\n");
                break;
            case 2:
                printf("You follow the sound of the whispering stream.\n");
                printf("The water sparkles as it flows gracefully over stones, inviting you to stop and reflect.\n");
                break;
            case 3:
                printf("You approach the ancient oak tree, its gnarled roots telling stories of time.\n");
                printf("You feel a deep connection to the earth beneath your feet.\n");
                break;
            default:
                printf("That was an unexpected choice. Let's try again.\n");
        }
    }
}

int main() {
    printWelcome();
    printInstructions();
    exploreForest();
    return 0;
}