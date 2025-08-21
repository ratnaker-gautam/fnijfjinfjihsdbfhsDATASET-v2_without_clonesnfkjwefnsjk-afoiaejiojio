//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: protected
#include <stdio.h>    // For standard input/output functions
#include <stdlib.h>   // For random number generation
#include <time.h>     // For seeding the random number generator

#define MAX_FORTUNES 10
#define MAX_QUESTIONS 3

// Function to get a random fortune
const char* get_fortune() {
    const char* fortunes[MAX_FORTUNES] = {
        "You will find great success in your endeavors.",
        "Love is just around the corner.",
        "An unexpected surprise awaits you.",
        "You will encounter an old friend soon.",
        "Travel plans are in your future.",
        "Patience is key; good things come to those who wait.",
        "A new opportunity will present itself.",
        "Happiness comes from within; cherish your inner peace.",
        "You will learn something new and valuable today.",
        "Your positivity will bring you great fortune."
    };
    
    int random_index = rand() % MAX_FORTUNES; // Generate a random index
    return fortunes[random_index];             // Return a random fortune
}

// Function to ask the user a question and get a response
void ask_question(const char* question) {
    char response[100];
    printf("%s ", question);
    fgets(response, sizeof(response), stdin); // Get user response
}

// The main function where the execution starts
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // A welcome message for the user
    printf("Welcome to the Automated Fortune Teller!\n");
    printf("I will ask you a few questions and reveal your fortune.\n\n");

    // Set of questions to ask the user
    const char* questions[MAX_QUESTIONS] = {
        "What is your name?",
        "What is your favorite color?",
        "What is your biggest dream?"
    };

    // Loop through the questions array
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        ask_question(questions[i]); // Ask the question
    }

    // Generate and display the fortune
    const char* fortune = get_fortune();
    printf("\nYour fortune is: %s\n", fortune);

    // Closing message
    printf("Thank you for visiting! Have a blessed day!\n");
    
    return 0; // Exit the program successfully
}