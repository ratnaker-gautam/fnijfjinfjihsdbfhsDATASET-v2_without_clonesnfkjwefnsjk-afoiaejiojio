//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of fortunes
#define MAX_FORTUNES 100

// Define the maximum length of a fortune
#define MAX_LENGTH 256

// Define the fortunes
char* fortunes[MAX_FORTUNES] = {
    "You will meet a tall, dark stranger.",
    "A great adventure awaits you.",
    "You will find true love in the most unexpected place.",
    "A financial windfall is coming your way.",
    "You will be successful in all your endeavors.",
    "A long-lost friend will reappear in your life.",
    "You will overcome a great challenge and emerge victorious.",
    "Your dreams will come true, but not in the way you expect.",
    "You will experience a major life change, but it will be for the better.",
    "A new opportunity will present itself to you, but you must act quickly."
};

// Define the number of fortunes
int num_fortunes = sizeof(fortunes) / sizeof(fortunes[0]);

// Function to generate a random fortune
char* get_fortune() {
    return fortunes[rand() % num_fortunes];
}

// Function to print a fortune
void print_fortune(char* fortune) {
    printf("%s\n", fortune);
}

// Function to run the fortune teller
void run_fortune_teller() {
    char input[MAX_LENGTH];
    char* fortune;

    // Get the user's name
    printf("What is your name? ");
    fgets(input, MAX_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';

    // Greet the user
    printf("Hello, %s! I am the automated fortune teller.\n", input);

    // Ask the user how many fortunes they want
    printf("How many fortunes would you like me to tell? ");
    fgets(input, MAX_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';
    int num_fortunes_requested = atoi(input);

    // Tell the requested number of fortunes
    for (int i = 0; i < num_fortunes_requested; i++) {
        fortune = get_fortune();
        printf("Here is your fortune: %s\n", fortune);
        print_fortune(fortune);
    }
}

int main() {
    srand(time(NULL));
    run_fortune_teller();
    return 0;
}