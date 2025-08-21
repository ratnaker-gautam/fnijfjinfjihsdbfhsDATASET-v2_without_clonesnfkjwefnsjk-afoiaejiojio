//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 10
#define MAX_DESC_LENGTH 256

// Structure to hold conspiracy theory components
typedef struct {
    char* event;
    char* group;
    char* motive;
    char* technique;
} ConspiracyTheory;

// Function to generate a random index
int getRandomIndex(int max) {
    return rand() % max;
}

// Function to append strings safely
void appendStrings(char* dest, const char* src) {
    strcat(dest, src);
}

// Function to generate a conspiracy theory
void generateTheory(ConspiracyTheory* theory) {
    char events[][50] = {
        "The moon landing",
        "The fall of the Berlin Wall",
        "The assassination of JFK",
        "The COVID-19 pandemic",
        "Climate change negotiations",
        "The 9/11 attacks",
        "Area 51",
        "The flat Earth movement",
        "The rise of electric cars",
        "The stock market crash"
    };

    char groups[][50] = {
        "secret societies",
        "government agencies",
        "big pharmaceutical companies",
        "tech billionaires",
        "the media",
        "aliens",
        "environmentalists",
        "the banking elite",
        "scientists",
        "Hollywood"
    };

    char motives[][50] = {
        "to control the population",
        "to manipulate global economics",
        "to harness alien technology",
        "to ensure their survival",
        "to create chaos",
        "to suppress dissent",
        "to gain political power",
        "to sell more products",
        "to distract the public",
        "to hide the truth"
    };

    char techniques[][50] = {
        "fabricated media",
        "manipulation of public opinion",
        "distracting events",
        "deep fake technology",
        "pharmaceutical products",
        "controlled opposition",
        "social media algorithms",
        "false flag operations",
        "scientific studies",
        "celebrity endorsements"
    };

    // Assign random elements to the theory structure
    theory->event = events[getRandomIndex(10)];
    theory->group = groups[getRandomIndex(10)];
    theory->motive = motives[getRandomIndex(10)];
    theory->technique = techniques[getRandomIndex(10)];
}

// Function to print the conspiracy theory
void printTheory(ConspiracyTheory* theory) {
    char description[MAX_DESC_LENGTH] = "The theory states that ";

    // Build the theory description
    appendStrings(description, theory->group);
    appendStrings(description, " orchestrated ");
    appendStrings(description, theory->event);
    appendStrings(description, " ");
    appendStrings(description, theory->motive);
    appendStrings(description, " using ");
    appendStrings(description, theory->technique);
    appendStrings(description, ".");

    printf("%s\n", description);
}

// Main function to run the program
int main() {
    srand(time(NULL)); // Seed the random number generator

    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("Here are some conspiracy theories:\n\n");

    // Generate and print multiple conspiracy theories
    for (int i = 0; i < MAX_THEORIES; i++) {
        ConspiracyTheory theory;
        generateTheory(&theory);
        printTheory(&theory);
        printf("\n");
    }

    return 0;
}