//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 10
#define MAX_NAME_LENGTH 100
#define MAX_QUESTION_LENGTH 256

void print_fortune(const char *name, const char *fortune) {
    printf("\n%s, your fortune is:\n\"%s\"\n", name, fortune);
}

void generate_fortune(const char *name) {
    const char *fortunes[MAX_FORTUNES] = {
        "You will find great fortune in unexpected places.",
        "A thrilling time is in your immediate future.",
        "Your hard work will pay off soon.",
        "Listen to your heart and make that difficult decision.",
        "A new friendship is on the horizon.",
        "The next few days will bring you joy and happiness.",
        "You will overcome an important challenge.",
        "A surprise gift is coming your way.",
        "Be cautious; a big change is ahead.",
        "Your kindness will bring you unexpected rewards."
    };

    srand(time(NULL));  // Seed for random number generation
    int random_index = rand() % MAX_FORTUNES;  // Get a random fortune

    print_fortune(name, fortunes[random_index]);
}

int main() {
    char name[MAX_NAME_LENGTH];
    char question[MAX_QUESTION_LENGTH];

    printf("Welcome to the Automated Fortune Teller!\n");
    printf("Please enter your name: ");
    fgets(name, MAX_NAME_LENGTH, stdin);
    
    // Remove the newline character read by fgets
    name[strcspn(name, "\n")] = 0;

    printf("What question do you want to ask?\n");
    fgets(question, MAX_QUESTION_LENGTH, stdin);
    
    // Remove the newline character read by fgets
    question[strcspn(question, "\n")] = 0;

    printf("\nAsking your question: \"%s\"\n", question);
    generate_fortune(name);
    
    printf("\nThank you for visiting the Automated Fortune Teller!\n");
    return 0;
}