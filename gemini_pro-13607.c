//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

// Structure to hold the fortune and its probability
typedef struct {
    char *fortune;
    int probability;
} Fortune;

// Array of fortunes
Fortune fortunes[] = {
    {"You will have a long and happy life.", 10},
    {"You will be rich and famous.", 5},
    {"You will find true love.", 7},
    {"You will travel the world.", 9},
    {"You will make a difference in the world.", 3},
};

// Function to generate a random fortune
Fortune *generate_fortune() {
    // Get a random number between 0 and the sum of all probabilities
    int random_number = rand() % 34;

    // Iterate over the fortunes to find the one that matches the random number
    for (int i = 0; i < 5; i++) {
        if (random_number < fortunes[i].probability) {
            return &fortunes[i];
        } else {
            random_number -= fortunes[i].probability;
        }
    }

    // If no fortune is found, return NULL
    return NULL;
}

// Function to print a fortune
void print_fortune(Fortune *fortune) {
    printf("%s\n", fortune->fortune);
}

// Function to tell a fortune
void tell_fortune() {
    // Generate a random fortune
    Fortune *fortune = generate_fortune();

    // If a fortune was generated, print it
    if (fortune) {
        print_fortune(fortune);
    } else {
        printf("Sorry, I couldn't generate a fortune for you.\n");
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Tell a fortune
    tell_fortune();

    return 0;
}