//LLAMA2-13B DATASET v1.0 Category: Game ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

// Define some colors to add some flair to our program! 🎨
#define GREEN    "\033[32m"
#define RED      "\033[31m"
#define YELLOW   "\033[33m"
#define BOLD     "\033[1m"

// Function to print a message with some flair! 😄
void print_message(const char* message) {
    printf("%s%s%s", GREEN, message, YELLOW);
}

// Function to generate a random number between 1 and 100. 🎲
int get_random_number() {
    return (rand() % 100) + 1;
}

// Function to print a random message. 🤔
void print_random_message() {
    int random_number = get_random_number();
    char message[50];

    // Generate a random message based on the random number. 😱
    switch (random_number) {
        case 1:
            strcpy(message, "Happy Birthday!");
            break;
        case 2:
            strcpy(message, "Merry Christmas!");
            break;
        case 3:
            strcpy(message, "Happy New Year!");
            break;
        default:
            strcpy(message, "Surprise!");
            break;
    }

    print_message(message);
}

int main() {
    srand(time(NULL));  // Seed the random number generator. 🔨

    // Print a random message. 📣
    print_random_message();

    // Print a message with some flair! 🎉
    print_message("Let's get this party started!");

    // Print another random message. 📣
    print_random_message();

    return 0;  // The program completed successfully! 😃
}