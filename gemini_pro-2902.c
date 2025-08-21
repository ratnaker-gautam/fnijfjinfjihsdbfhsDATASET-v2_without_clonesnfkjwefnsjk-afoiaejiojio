//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Array of conspiracy theories
char *theories[] = {
    "The moon landing was faked.",
    "The Earth is flat.",
    "9/11 was an inside job.",
    "Aliens are watching us.",
    "The government is controlling the weather.",
    "The Illuminati is real.",
    "JFK was assassinated by the CIA.",
    "The Loch Ness Monster is real.",
    "Bigfoot exists.",
    "The Bermuda Triangle is a portal to another dimension."
};

// Array of questions
char *questions[] = {
    "Have you ever wondered if...",
    "Is it possible that...",
    "What if...",
    "Could it be true that...",
    "Is it a coincidence that...",
    "What are the chances that...",
    "Have you ever considered the possibility that...",
    "What if we're all being lied to about...",
    "Is the truth really what we think it is?",
    "What if everything we know is wrong?"
};

// Function to generate a random conspiracy theory
char *generate_theory() {
    // Get a random number between 0 and the number of theories
    int index = rand() % (sizeof(theories) / sizeof(theories[0]));

    // Return the theory at the random index
    return theories[index];
}

// Function to generate a random question
char *generate_question() {
    // Get a random number between 0 and the number of questions
    int index = rand() % (sizeof(questions) / sizeof(questions[0]));

    // Return the question at the random index
    return questions[index];
}

// Function to print a random conspiracy theory
void print_theory() {
    // Generate a random theory
    char *theory = generate_theory();

    // Print the theory
    printf("%s\n", theory);
}

// Function to print a random question
void print_question() {
    // Generate a random question
    char *question = generate_question();

    // Print the question
    printf("%s\n", question);
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Print a welcome message
    printf("Welcome to the Random Conspiracy Theory Generator!\n");

    // Print a random conspiracy theory
    print_theory();

    // Print a random question
    print_question();

    return 0;
}