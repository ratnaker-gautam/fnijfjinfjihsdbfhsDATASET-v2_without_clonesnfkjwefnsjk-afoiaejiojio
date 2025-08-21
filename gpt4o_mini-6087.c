//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 10
#define BUFFER_SIZE 256

// Define the structure of a fortune
typedef struct Fortune {
    char message[BUFFER_SIZE];
} Fortune;

// Function to initialize the fortunes
void initializeFortunes(Fortune *fortunes) {
    strcpy(fortunes[0].message, "You will find a hidden talent soon.");
    strcpy(fortunes[1].message, "Beware of unexpected visitors!");
    strcpy(fortunes[2].message, "A thrilling opportunity is on your horizon.");
    strcpy(fortunes[3].message, "You will win a game of chance this week.");
    strcpy(fortunes[4].message, "An old friend will reach out to you.");
    strcpy(fortunes[5].message, "Your creativity will shine in unexpected places.");
    strcpy(fortunes[6].message, "A great adventure awaits you.");
    strcpy(fortunes[7].message, "A secret admirer will reveal themselves soon.");
    strcpy(fortunes[8].message, "You will encounter someone who's a great listener.");
    strcpy(fortunes[9].message, "Fortune favors the bold—go take that leap of faith!");
}

// Function to display the fortunes
void displayFortune(Fortune *fortunes, int index) {
    printf("\n✨ Your Fortune: %s ✨\n", fortunes[index].message);
}

int main() {
    Fortune fortunes[MAX_FORTUNES];
    int choice;
    srand(time(NULL)); // Seed the random number generator

    // Initialize fortunes
    initializeFortunes(fortunes);

    printf("Welcome to the Ephemeral Fortune Teller! 🌟\n");
    printf("I can predict your future based on your inputs.\n\n");

    // Main loop to continue fortune telling
    do {
        printf("Enter a number between 1 and %d to reveal your fortune (0 to exit): ", MAX_FORTUNES);
        scanf("%d", &choice);

        if (choice > 0 && choice <= MAX_FORTUNES) {
            displayFortune(fortunes, choice - 1);
        } else if (choice == 0) {
            printf("Thank you for visiting the Ephemeral Fortune Teller. Goodbye! 👋\n");
            break;
        } else {
            printf("Invalid input. Please try again.\n");
        }

        // Random Fortune on special choice
        if (choice == 11) {
            int randomIndex = rand() % MAX_FORTUNES; // Get a random fortune
            printf("\n🌌 Here's a surprise fortune for you: ");
            displayFortune(fortunes, randomIndex);
        }
        
        // Ask if they want another fortune
        printf("Would you like to choose another number or enter 11 for a surprise? (1 for Yes / 0 for No): ");
        scanf("%d", &choice);
        
    } while (choice == 1);

    return 0;
}