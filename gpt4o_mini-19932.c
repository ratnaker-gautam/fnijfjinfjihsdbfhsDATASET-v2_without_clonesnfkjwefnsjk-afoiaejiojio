//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_FORTUNES 10
#define NUM_CATEGORIES 5

const char *fortunes[NUM_FORTUNES] = {
    "You will have a pleasant surprise soon.",
    "An old friend will reappear in your life.",
    "A major decision awaits you; choose wisely.",
    "Expect great news from a distant relative.",
    "You will find an opportunity to travel soon.",
    "Your determination will lead to success.",
    "You will meet someone fascinating this week.",
    "Financial gain is on the horizon.",
    "A challenge will reveal your true potential.",
    "Love is closer than you think."
};

const char *categories[NUM_CATEGORIES] = {
    "Love",
    "Career",
    "Health",
    "Wealth",
    "Friendship"
};

void display_intro() {
    printf("===========================================\n");
    printf("           Welcome to the Fortune Teller!           \n");
    printf("===========================================\n");
    printf("Please think about a specific question or area of your life.\n");
    printf("You can ask about Love, Career, Health, Wealth, or Friendship.\n");
    printf("After you make your choice, I will reveal your fortune.\n");
}

void display_fortune(const char *category) {
    // Seed the random number generator for unique results
    srand(time(NULL));
    
    // Select a random fortune from the array
    int randomIndex = rand() % NUM_FORTUNES;
    printf("\nYour fortune regarding %s: %s\n", category, fortunes[randomIndex]);
}

int main() {
    char userInput[20];
    
    display_intro();
    
    // Get user input for the category
    printf("\nPlease enter a category (Love, Career, Health, Wealth, Friendship): ");
    fgets(userInput, sizeof(userInput), stdin);
    
    // Remove newline character from fgets
    userInput[strcspn(userInput, "\n")] = 0;

    // Compare input and display appropriate fortune
    for (int i = 0; i < NUM_CATEGORIES; i++) {
        if (strcasecmp(userInput, categories[i]) == 0) {
            display_fortune(categories[i]);
            return 0;  // Exit after displaying fortune
        }
    }

    // If input doesn't match any category
    printf("Oops! I didn't recognize that category.\n");
    printf("Please restart the program and try again.\n");
    
    return 1;  // Indicate an error occurred
}