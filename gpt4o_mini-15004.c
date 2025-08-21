//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 10

const char *fortunes[MAX_FORTUNES] = {
    "You will discover a hidden talent.",
    "A surprising opportunity will come your way.",
    "Trust your intuition; it is spot on!",
    "A journey awaits you in the near future.",
    "You will meet someone who will change your life.",
    "Your hard work will soon pay off!",
    "Happiness is around the corner, embrace it!",
    "A great adventure will soon unfold before you.",
    "Expect good news from a distant friend.",
    "You will find joy in the simplest of things."
};

void printWittyMessage() {
    printf("\n\n🎉✨ Welcome to the Amazing Automated Fortune Teller! ✨🎉\n");
    printf("Please ask a question, and I will reveal your fortune!\n");
    printf("Type 'exit' if you wish to leave this magical world.\n");
}

void deliverFortune() {
    srand(time(0)); // Seed the random number generator
    int index = rand() % MAX_FORTUNES; // Pick a random fortune
    printf("\033[1;32mYour Fortune: %s \033[0m\n", fortunes[index]); // Set color to green
}

int main() {
    char question[256];

    printWittyMessage();

    while (1) {
        printf("\n🎩 Ask your question: ");
        fgets(question, sizeof(question), stdin);

        // Remove trailing newline character
        size_t len = strlen(question);
        if (len > 0 && question[len - 1] == '\n') {
            question[len - 1] = '\0';
        }

        // Check for exit command
        if (strcasecmp(question, "exit") == 0) {
            printf("\033[1;31mThank you for visiting the Automated Fortune Teller! Goodbye! ✨\033[0m\n");
            break;
        }

        // Deliver a fortune
        deliverFortune();
    }

    return 0;
}