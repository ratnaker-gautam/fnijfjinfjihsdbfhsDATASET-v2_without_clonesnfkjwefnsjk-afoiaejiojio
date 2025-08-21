//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 10
#define MAX_INPUT_LENGTH 100
#define MAX_NAME_LENGTH 30

const char* fortunes[MAX_FORTUNES] = {
    "You will find success in unexpected places.",
    "A new friend will bring you joy.",
    "Believe in yourself and great things will happen.",
    "The stars are aligned in your favor!",
    "An old acquaintance will contact you soon.",
    "Happiness lies in your own hands.",
    "Challenges will turn into opportunities.",
    "A surprise awaits you in the near future.",
    "A financial windfall is coming your way.",
    "You will soon meet someone special."
};

void printWelcome() {
    printf("Welcome to the Automated Fortune Teller!\n");
    printf("You can ask your question, and I will provide you a fortune.\n");
    printf("Type 'exit' to leave the fortune teller at any time.\n\n");
}

void getUserName(char *name) {
    printf("Before we begin, what is your name? ");
    fgets(name, MAX_NAME_LENGTH, stdin);
    // Remove newline character from input
    size_t len = strlen(name);
    if (len > 0 && name[len-1] == '\n') {
        name[len-1] = '\0';
    }
    printf("\nHello, %s! Let's start the fortune-telling.\n\n", name);
}

void askQuestion() {
    printf("Ask me a question about your future: ");
}

void generateFortune() {
    srand(time(NULL));
    int index = rand() % MAX_FORTUNES;
    printf("Your fortune:\n%s\n\n", fortunes[index]);
}

int main() {
    char name[MAX_NAME_LENGTH];
    char question[MAX_INPUT_LENGTH];

    printWelcome();
    getUserName(name);

    while (1) {
        askQuestion();
        fgets(question, MAX_INPUT_LENGTH, stdin);

        // Remove newline character from question
        size_t len = strlen(question);
        if (len > 0 && question[len-1] == '\n') {
            question[len-1] = '\0';
        }

        // Check for exit command
        if (strcmp(question, "exit") == 0) {
            printf("Thank you for visiting the Automated Fortune Teller. Goodbye, %s!\n", name);
            break;
        }

        generateFortune();
        printf("Would you like to ask another question? (yes/no): ");
        fgets(question, MAX_INPUT_LENGTH, stdin);

        // Handle user input for asking another question
        len = strlen(question);
        if (len > 0 && question[len-1] == '\n') {
            question[len-1] = '\0';
        }
        if (strcmp(question, "no") == 0) {
            printf("Thank you for visiting the Automated Fortune Teller. Goodbye, %s!\n", name);
            break;
        }
    }

    return 0;
}