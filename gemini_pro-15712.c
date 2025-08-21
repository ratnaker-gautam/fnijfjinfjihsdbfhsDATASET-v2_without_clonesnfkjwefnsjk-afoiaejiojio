//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the fortunes
const char *fortunes[] = {
    "You will find happiness in the simplest of things.",
    "Your future is bright, so don't be afraid to dream big.",
    "You have the power to make your dreams come true.",
    "Be careful what you wish for, it may come true.",
    "The greatest wealth is health.",
    "A journey of a thousand miles begins with a single step.",
    "The best way to predict the future is to create it.",
    "The only limit is your imagination.",
    "You are stronger than you think.",
    "Don't give up on your dreams, no matter what.",
    "Believe in yourself and all that you are. Know that there is something inside you that is greater than any obstacle.",
    "The future belongs to those who believe in the beauty of their dreams.",
    "The greatest glory in living lies not in never falling, but in rising every time we fall.",
    "The only way to do great work is to love what you do.",
    "Your passion is your purpose. Find it and live it.",
    "The only person you are destined to become is the person you decide to be.",
    "Success is not final, failure is not fatal: it is the courage to continue that counts.",
    "Don't be afraid to fail. It's not the end of the world, and in many ways, it's the first step towards success.",
    "The future is uncertain. Embrace it."
};

// Get a random fortune
char *get_fortune() {
    // Seed the random number generator
    srand(time(NULL));

    // Get a random number between 0 and the number of fortunes
    int random_index = rand() % (sizeof(fortunes) / sizeof(char *));

    // Return the fortune at the random index
    return fortunes[random_index];
}

// Print the fortune
void print_fortune(char *fortune) {
    printf("Your fortune is: %s\n", fortune);
}

// Main function
int main() {
    // Get a random fortune
    char *fortune = get_fortune();

    // Print the fortune
    print_fortune(fortune);

    return 0;
}