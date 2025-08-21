//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 10

void printWelcomeMessage() {
    printf("************************************\n");
    printf("*       Welcome to your Fortune!   *\n");
    printf("************************************\n");
    printf("Ask a question and press Enter to see your fortune!\n");
    printf("Type 'exit' to leave the fortune teller.\n");
    printf("************************************\n");
}

void generateFortune() {
    // Array of possible fortunes
    const char *fortunes[MAX_FORTUNES] = {
        "You will find happiness in unexpected places.",
        "A new adventure is around the corner.",
        "Someone will soon reveal their true feelings for you.",
        "You will make a new friend this week.",
        "A great opportunity will present itself to you.",
        "Patience is a virtue—good things come to those who wait.",
        "Fortune favors the bold. Take a chance!",
        "Your creativity will lead you to success.",
        "You will overcome an obstacle that has been troubling you.",
        "A surprise is waiting for you just around the corner."
    };
    
    // Generate a random index
    int index = rand() % MAX_FORTUNES;
    printf("Your fortune: %s\n", fortunes[index]);
}

int main() {
    char question[256];

    // Seed the random number generator
    srand(time(NULL));

    printWelcomeMessage();

    while (1) {
        printf("\nAsk your question: ");
        fgets(question, sizeof(question), stdin);

        // Remove newline character from input
        question[strcspn(question, "\n")] = 0;

        // Check if the user wants to exit
        if (strcmp(question, "exit") == 0) {
            printf("Thank you for using the fortune teller. Goodbye!\n");
            break;
        }

        // Generate and print the fortune
        generateFortune();
    }

    return 0;
}