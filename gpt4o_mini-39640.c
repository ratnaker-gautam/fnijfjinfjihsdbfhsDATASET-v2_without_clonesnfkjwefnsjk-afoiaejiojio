//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FORTUNES 10

void display_intro() {
    printf("Welcome to the Automated Fortune Teller!\n");
    printf("Ask a yes/no question and see what the future holds for you!\n");
    printf("Type 'exit' to quit the program at any time.\n\n");
}

void get_user_input(char *input, size_t size) {
    printf("Ask your question: ");
    fgets(input, size, stdin);
    // Remove newline character from the input
    input[strcspn(input, "\n")] = 0;
}

const char *get_fortune() {
    // Array of fortune responses
    const char *fortunes[NUM_FORTUNES] = {
        "Yes, definitely!",
        "Absolutely not.",
        "It's unmistakably in your favor.",
        "You may rely on it.",
        "Outlook not so good.",
        "Yes, but be cautious.",
        "Don't count on it.",
        "Yes, but take your time.",
        "Very doubtful.",
        "Ask again later."
    };

    // Generate a random index
    int index = rand() % NUM_FORTUNES;
    return fortunes[index];
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    char question[256]; // Create a buffer to store user questions
    display_intro(); // Display introduction message

    while (1) {
        get_user_input(question, sizeof(question)); // Get user's question
        
        // Check if the user wants to exit
        if (strcmp(question, "exit") == 0) {
            printf("Thank you for visiting the Automated Fortune Teller! Goodbye!\n");
            break; // Exit the loop
        }

        // Generate and display a fortune
        const char *fortune = get_fortune();
        printf("Fortune: %s\n\n", fortune);
    }

    return 0; // Indicate successful termination
}