//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 10
#define FORTUNE_LENGTH 256

// A structure to hold fortune information
typedef struct {
    char fortune[FORTUNE_LENGTH];
} Fortune;

// Function prototypes
void initializeFortunes(Fortune fortunes[]);
void displayFortune(Fortune fortune);

int main() {
    srand(time(NULL)); // Seed the random number generator

    Fortune fortunes[MAX_FORTUNES];
    
    // Initialize the array with fortune messages
    initializeFortunes(fortunes);
    
    // Display a welcome message and instructions
    printf("\n================================\n");
    printf("       Welcome to the Artful     \n");
    printf("       C Automated Fortune Teller \n");
    printf("================================\n");
    printf("Press Enter to receive your fortune...\n");
    getchar(); // Wait for the user input

    // Generate a random fortune
    int randomIndex = rand() % MAX_FORTUNES; // Get a random index
    displayFortune(fortunes[randomIndex]);

    // Additional interaction
    char choice;
    do {
        printf("\nWould you like to receive another fortune? (y/n): ");
        choice = getchar();
        while (getchar() != '\n'); // Clear the input buffer

        if (choice == 'y' || choice == 'Y') {
            randomIndex = rand() % MAX_FORTUNES;
            displayFortune(fortunes[randomIndex]);
        }
    } while (choice == 'y' || choice == 'Y');

    printf("\nThank you for visiting the Artful C Automated Fortune Teller.\n");
    printf("May your paths be bright and your fortunes ever in your favor!\n");
    
    return 0;
}

// Function to initialize fortunes
void initializeFortunes(Fortune fortunes[]) {
    const char *messages[MAX_FORTUNES] = {
        "The secrets of the future lie within your heart.",
        "Adventure awaits; embrace it with open arms.",
        "A great opportunity will present itself soon.",
        "Patience is the key to unlocking your dreams.",
        "Your creativity will lead you to unexpected places.",
        "Change is on the horizon; prepare yourself.",
        "Trust your instincts; they are your greatest guide.",
        "A surprise from a close friend is imminent.",
        "The stars align in your favor today.",
        "Embrace the unknown; it holds the key to your destiny."
    };

    for (int i = 0; i < MAX_FORTUNES; i++) {
        snprintf(fortunes[i].fortune, FORTUNE_LENGTH, "%s", messages[i]);
    }
}

// Function to display the fortune
void displayFortune(Fortune fortune) {
    printf("\nYour fortune: \n\"%s\"\n", fortune.fortune);
}