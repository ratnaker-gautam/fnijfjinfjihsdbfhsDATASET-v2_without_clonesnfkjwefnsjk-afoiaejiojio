//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 10

// Function to print a welcome message
void welcomeMessage() {
    printf("Welcome to the Automated Fortune Teller!\n");
    printf("You will receive insightful fortunes based on your queries.\n");
    printf("Type 'exit' to end the fortune-telling session.\n\n");
}

// Function to provide a random fortune
void tellFortune() {
    const char *fortunes[MAX_FORTUNES] = {
        "You will find great success in your endeavors!",
        "A surprise adventure awaits you this week.",
        "Happiness will knock on your door soon.",
        "A friend is hiding a secret from you.",
        "Fortune favors the brave; take a leap of faith!",
        "You will meet someone who will change your perspective.",
        "Trust your instincts; they are correct.",
        "A new opportunity will present itself shortly.",
        "Your future is as bright as your spirit!",
        "Love is in the air; keep your heart open."
    };
    
    // Seed the random number generator
    srand(time(NULL));
    int randomIndex = rand() % MAX_FORTUNES;
    printf("Your fortune: %s\n", fortunes[randomIndex]);
}

int main() {
    char userInput[50];
    
    welcomeMessage();

    while(1) {
        printf("Ask for your fortune or type 'exit' to quit: ");
        fgets(userInput, sizeof(userInput), stdin);
        
        // Remove newline character from fgets
        userInput[strcspn(userInput, "\n")] = 0;

        if (strcmp(userInput, "exit") == 0) {
            printf("Thank you for visiting the Fortune Teller! Goodbye!\n");
            break; // Exit the loop
        } else {
            tellFortune(); // Provide a fortune
        }

        printf("\n"); // Print a new line for readability
    }

    return 0;
}