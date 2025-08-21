//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CONSPIRACIES 10
#define MAX_FACTS 5
#define MAX_CONCLUSIONS 5

// Structure to store a conspiracy theory component
typedef struct {
    char premise[100];
    char fact[100];
    char conclusion[100];
} ConspiracyTheory;

// Function declarations
void generateTheory(ConspiracyTheory theories[MAX_CONSPIRACIES]);
void printTheory(ConspiracyTheory theory);
void displayRandomTheory(ConspiracyTheory theories[MAX_CONSPIRACIES]);

// Randomly populating conspiracy theories
void generateTheory(ConspiracyTheory theories[MAX_CONSPIRACIES]) {
    const char *premises[] = {
        "Aliens are planning to invade Earth",
        "The moon landing was staged",
        "Bigfoot is an undercover government agent",
        "Lizard people control world leaders",
        "Vaccines are a means of population control",
        "The earth is flat and the government hides it",
        "Time travelers are influencing historical events",
        "The weather is controlled by a secret organization",
        "Astrology works because of government mind control",
        "Cryptocurrency is a ploy to track your spending"
    };
    
    const char *facts[] = {
        "Documents were found in Area 51",
        "There are no footprints near the landing site",
        "Eyewitness accounts suggest supernatural characteristics",
        "Many politicians have been seen with unusual features",
        "Studies show increased surveillance post-vaccination",
        "Every map needs a disclaimer about 'the edge'",
        "Photos show discrepancies in timelines",
        "Clouds change mysteriously during elections",
        "Moon phases correspond with political movements",
        "Stock market fluctuations appear on astrological dates"
    };
    
    const char *conclusions[] = {
        "We must take action now!",
        "Trust no one and question everything.",
        "The truth is out there, hiding in plain sight.",
        "The government is not telling us everything.",
        "Only the enlightened will understand."
    };
    
    srand(time(NULL)); // Seed the random number generator

    for (int i = 0; i < MAX_CONSPIRACIES; i++) {
        strcpy(theories[i].premise, premises[rand() % 10]);
        strcpy(theories[i].fact, facts[rand() % 10]);
        strcpy(theories[i].conclusion, conclusions[rand() % 5]);
    }
}

// Function to print a conspiracy theory
void printTheory(ConspiracyTheory theory) {
    printf("Premise: %s\n", theory.premise);
    printf("Fact: %s\n", theory.fact);
    printf("Conclusion: %s\n\n", theory.conclusion);
}

// Function to display a random conspiracy theory
void displayRandomTheory(ConspiracyTheory theories[MAX_CONSPIRACIES]) {
    int randomIndex = rand() % MAX_CONSPIRACIES;
    printTheory(theories[randomIndex]);
}

int main() {
    ConspiracyTheory theories[MAX_CONSPIRACIES];

    // Generate conspiracy theories
    generateTheory(theories);

    // Display random theories
    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    for (int i = 0; i < 5; i++) {
        printf("Conspiracy Theory #%d:\n", i + 1);
        displayRandomTheory(theories);
    }

    return 0;
}