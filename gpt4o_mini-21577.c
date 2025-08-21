//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 10
#define MAX_QUESTION_LENGTH 100

// Function declarations
void print_fortune(const char *question);
char *get_random_fortune();

int main() {
    char question[MAX_QUESTION_LENGTH];

    // Seed the random number generator
    srand(time(0));

    printf("Welcome to the Automated Fortune Teller!\n");
    printf("Ask a question, and I will reveal your fortune!\n");
    printf("Type 'exit' to quit the program.\n\n");

    while (1) {
        printf("Your question: ");
        fgets(question, sizeof(question), stdin);

        // Remove the newline character from the input
        question[strcspn(question, "\n")] = 0;

        // Exit condition
        if (strcmp(question, "exit") == 0) {
            printf("Farewell! May your future be bright!\n");
            break;
        }

        // Print the fortune
        print_fortune(question);
    }

    return 0;
}

// Function to print the fortune based on the user's question
void print_fortune(const char *question) {
    printf("You asked: %s\n", question);
    printf("Your fortune: %s\n", get_random_fortune());
}

// Function to generate and return a random fortune
char *get_random_fortune() {
    static const char *fortunes[MAX_FORTUNES] = {
        "A new opportunity is heading your way.",
        "You will find great joy in a small detail today.",
        "Beware of unexpected events in the near future.",
        "Your kindness will lead to unexpected rewards.",
        "An old friend will reach out to you soon.",
        "Adventure awaits; embrace it!",
        "Trust your instincts, they are leading you correctly.",
        "Your hard work will soon pay off.",
        "Change is on the horizon; welcome it with open arms.",
        "You will meet someone who inspires you."
    };

    int random_index = rand() % MAX_FORTUNES;
    return (char *)fortunes[random_index];
}