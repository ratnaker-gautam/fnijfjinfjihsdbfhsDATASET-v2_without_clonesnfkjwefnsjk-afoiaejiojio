//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void printWelcomeMessage() {
    printf("=====================================\n");
    printf("       Welcome to the Fortune Teller\n");
    printf("=====================================\n");
    printf("Ask me a question, and I will reveal your future!\n");
    printf("Enter 'exit' to leave the session anytime.\n");
}

void printFortune(int fortuneIndex) {
    const char *fortunes[] = {
        "You will find happiness in unexpected places.",
        "A great opportunity will present itself soon.",
        "Your hard work will soon pay off.",
        "A smile from a stranger will brighten your day.",
        "An old friend will reappear in your life.",
        "A financial windfall is coming your way.",
        "Your confidence will lead to success in your endeavors.",
        "You’ll receive good news by the end of the week.",
        "A leap of faith will lead to great rewards.",
        "Trust your intuition; it will guide you well."
    };
    // Ensure that we choose a fortune that matches the index
    printf("Your fortune: %s\n", fortunes[fortuneIndex]);
}

int main() {
    char question[256];
    
    // Initialize random number generator
    srand((unsigned int)time(NULL));
    
    printWelcomeMessage();

    while (1) {
        printf("\nAsk your question: ");
        fgets(question, sizeof(question), stdin);
        
        // Check for exit command
        if (strncmp(question, "exit", 4) == 0) {
            printf("Thank you for visiting the fortune teller! Goodbye!\n");
            break;
        }
        
        // Introduce a small delay for dramatic effect
        printf("Thinking...");
        for (int i = 0; i < 3; i++) {
            printf(".");
            fflush(stdout);
            usleep(500000); // Sleep for 500 milliseconds
        }
        printf("\n");

        // Generate and print the fortune
        int fortuneIndex = rand() % 10; // Random index 0-9
        printFortune(fortuneIndex);
    }

    return 0;
}