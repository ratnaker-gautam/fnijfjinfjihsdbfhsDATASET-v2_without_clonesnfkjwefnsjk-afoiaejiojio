//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 10
#define MAX_LENGTH 256

void displayFortunes(char fortunes[][MAX_LENGTH], int size) {
    printf("Your Available Fortunes:\n");
    for (int i = 0; i < size; i++) {
        printf("%d. %s\n", i + 1, fortunes[i]);
    }
}

void tellFortune(char fortunes[][MAX_LENGTH], int size) {
    // Seed the random number generator
    srand(time(0));
    int randomIndex = rand() % size; // Random number generation

    // Present a randomly selected fortune
    printf("Your fortune is: %s\n", fortunes[randomIndex]);
}

int main() {
    // Array of fortunes
    char fortunes[MAX_FORTUNES][MAX_LENGTH] = {
        "A journey of a thousand miles begins with one step.",
        "You will find great luck in your endeavors.",
        "An unexpected event will lead you to greatness.",
        "Beware of false friends, for they will lead you astray.",
        "Happiness is just around the corner.",
        "Be brave! Fortune favors the bold.",
        "The end you seek lies within your grasp.",
        "You will soon make a new friend.",
        "Your intuition is strong; trust it.",
        "A change of perspective will bring clarity."
    };

    // Introduction to the fortune telling session
    printf("Welcome, dear Seeker, to the Automated Fortune Teller!\n");
    printf("In whispers of fate, we shall find truth. May the stars guide our quest.\n");

    // Display available fortunes
    displayFortunes(fortunes, MAX_FORTUNES);

    // Prompt the user for their willingness to hear their fortune
    char response[MAX_LENGTH];
    printf("\nWould you like to hear your fortune? (yes/no): ");
    fgets(response, MAX_LENGTH, stdin);
  
    // Clean up response for processing
    response[strcspn(response, "\n")] = 0; // Remove newline character

    if (strcasecmp(response, "yes") == 0) {
        // Tell the fortune
        tellFortune(fortunes, MAX_FORTUNES);
    } else {
        printf("As you wish, the future shall remain a mystery.\n");
    } 

    // Offer a farewell message
    printf("May the winds of fortune ever be in your favor.\n");
    return 0;
}