//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of fortunes
#define NUM_FORTUNES 10

// Define the array of fortunes
const char *fortunes[] = {
    "A beautiful, smart, and loving person will be coming into your life.",
    "A dubious friend may be an enemy in camouflage.",
    "A faithful friend is a strong defense.",
    "A journey of a thousand miles begins with a single step.",
    "A kind word is like a spring day.",
    "A new perspective will come with the new day.",
    "A smooth sea never made a skilled sailor.",
    "A wise man can see more from the bottom of a well than a fool can from a mountaintop.",
    "All the world's a stage, and all the men and women merely players.",
    "As a man thinketh, so shall he be."
};

// Get a random fortune
char *get_fortune() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random number between 0 and NUM_FORTUNES-1
    int random_number = rand() % NUM_FORTUNES;

    // Return the fortune at the random index
    return fortunes[random_number];
}

// Print the fortune
void print_fortune() {
    // Get a random fortune
    char *fortune = get_fortune();

    // Print the fortune
    printf("%s\n", fortune);
}

// Main function
int main() {
    // Print a welcome message
    printf("Welcome to the Automated Fortune Teller!\n");

    // Print a fortune
    print_fortune();

    // Return 0
    return 0;
}