//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 10
#define MAX_LENGTH 256

void displayInstructions() {
    printf("Welcome to the Automated Fortune Teller!\n");
    printf("Please follow the instructions below:\n");
    printf("1. Enter your name to receive a fortune.\n");
    printf("2. Type 'exit' to leave the Fortune Teller.\n");
}

void getFortunes(char fortunes[MAX_FORTUNES][MAX_LENGTH]) {
    strcpy(fortunes[0], "You will find happiness in unexpected places.");
    strcpy(fortunes[1], "A journey of a thousand miles begins with a single step.");
    strcpy(fortunes[2], "A surprise encounter will lead you to new opportunities.");
    strcpy(fortunes[3], "Expect good news to arrive soon.");
    strcpy(fortunes[4], "You will meet someone special this week.");
    strcpy(fortunes[5], "Now is the time to seize your dreams.");
    strcpy(fortunes[6], "Change is coming, embrace it with open arms.");
    strcpy(fortunes[7], "Your creativity will shine brightly today.");
    strcpy(fortunes[8], "Patience is your greatest virtue; use it wisely.");
    strcpy(fortunes[9], "Good fortune is around the corner; stay positive.");
}

int main() {
    char name[50];
    char fortunes[MAX_FORTUNES][MAX_LENGTH];
    int randomIndex;

    // Initialize random number generator
    srand(time(NULL));

    // Display instructions to the user
    displayInstructions();

    // Load fortunes into the array
    getFortunes(fortunes);

    while (1) {
        printf("\nEnter your name (or type 'exit' to quit): ");
        fgets(name, sizeof(name), stdin);
        name[strcspn(name, "\n")] = 0; // Remove newline character

        // Check if the user typed 'exit'
        if (strcmp(name, "exit") == 0) {
            printf("Thank you for visiting the fortune teller, %s. Goodbye!\n", name);
            break;
        }

        // Generate a random fortune
        randomIndex = rand() % MAX_FORTUNES;
        printf("Hello, %s! Here is your fortune: %s\n", name, fortunes[randomIndex]);
    }

    return 0;
}