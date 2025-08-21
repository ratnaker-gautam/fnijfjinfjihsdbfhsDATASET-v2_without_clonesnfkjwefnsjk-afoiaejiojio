//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of fortunes
#define MAX_FORTUNES 100

// Define the maximum length of a fortune
#define MAX_FORTUNE_LENGTH 80

// Define the fortunes
char *fortunes[] = {
    "You will have good luck today.",
    "A new opportunity will present itself to you.",
    "Your hard work will pay off soon.",
    "Someone will surprise you with a gift.",
    "You will meet someone special.",
    "You will receive a promotion at work.",
    "You will have a successful business trip.",
    "You will have a happy and fulfilling life.",
    "You will find true love.",
    "You will achieve your dreams."
};

// Function to generate a random number within a range
int rand_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate a random fortune
char *get_fortune() {
    return fortunes[rand_range(0, MAX_FORTUNES - 1)];
}

// Function to print a fortune
void print_fortune(char *fortune) {
    printf("%s\n", fortune);
}

// Main function
int main() {
    // Seed the random number generator with the current time
    srand(time(NULL));

    // Loop until the user wants to quit
    while (1) {
        // Print the menu
        printf("Automated Fortune Teller\n");
        printf("1. Get a fortune\n");
        printf("2. Quit\n");

        // Get the user's choice
        int choice;
        scanf("%d", &choice);

        // Perform the chosen action
        switch (choice) {
        case 1:
            // Get a random fortune
            char *fortune = get_fortune();

            // Print the fortune
            print_fortune(fortune);
            break;

        case 2:
            // Exit the program
            return 0;

        default:
            // Invalid choice, print an error message
            printf("Invalid choice.\n");
        }
    }

    return 0;
}