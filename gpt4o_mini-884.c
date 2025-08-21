//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 15
#define MAX_LENGTH 256

// Function prototypes
void printWelcomeMessage();
void printFortune(char fortune[MAX_LENGTH]);
void getRandomFortune(char fortunes[MAX_FORTUNES][MAX_LENGTH], char selectedFortune[MAX_LENGTH]);

int main() {
    char fortunes[MAX_FORTUNES][MAX_LENGTH] = {
        "You will find a hidden talent within yourself.",
        "Success is just around the corner, keep going!",
        "A surprise will come your way soon.",
        "Love is in the air, don't miss it!",
        "Your creativity knows no bounds.",
        "Adventure is calling you, are you ready?",
        "Expect the unexpected in your daily life.",
        "Change is on the horizon, embrace it.",
        "A long-lost friend will reconnect with you.",
        "Your hard work will pay off sooner than you think.",
        "You will discover a new passion in the coming days.",
        "Fortune favors the bold, take that leap!",
        "Happiness is found in simple things, enjoy them.",
        "You will inspire others with your actions.",
        "An opportunity that seems small may lead to great things."
    };

    char selectedFortune[MAX_LENGTH];

    // Print the welcome message
    printWelcomeMessage();

    // Get a random fortune
    getRandomFortune(fortunes, selectedFortune);

    // Print the selected fortune
    printFortune(selectedFortune);

    return 0;
}

// Function to print a welcome message
void printWelcomeMessage() {
    printf("**************************************\n");
    printf("*          C Automated Fortune Teller *\n");
    printf("**************************************\n");
    printf("Get ready to receive your fortune!\n");
    printf("Press Enter to reveal your destiny...\n");
    getchar(); // Wait for user to press Enter
}

// Function to select a random fortune
void getRandomFortune(char fortunes[MAX_FORTUNES][MAX_LENGTH], char selectedFortune[MAX_LENGTH]) {
    srand(time(NULL)); // Seed the random number generator
    int randomIndex = rand() % MAX_FORTUNES; // Get a random index
    strncpy(selectedFortune, fortunes[randomIndex], MAX_LENGTH); // Copy the fortune to the selectedFortune
}

// Function to print the selected fortune
void printFortune(char fortune[MAX_LENGTH]) {
    printf("Your fortune: \n");
    printf("%s\n", fortune);
    printf("**************************************\n");
    printf("Thank you for using the Fortune Teller!\n");
    printf("Remember, the future is always in motion...\n");
}