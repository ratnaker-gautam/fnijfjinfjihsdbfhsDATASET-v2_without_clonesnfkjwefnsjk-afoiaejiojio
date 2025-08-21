//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 256
#define NUM_THEORIES 5
#define NUM_FIGURES 5
#define NUM_MOTIVES 5

// Function prototypes
void generateTheory(int depth, char *theory);
void addFigure(char *theory);
void addMotive(char *theory);
char *generateRandomQuote();
char *randomElement(char *arr[], int size);

// Random conspiracy theory components
char *theories[NUM_THEORIES] = {
    "aliens control the weather",
    "the government is using mind control",
    "big pharma is hiding the cure for cancer",
    "celebrities are all clones",
    "the moon landing was staged"
};

char *figures[NUM_FIGURES] = {
    "the Illuminati",
    "secret lizard people",
    "the Freemasons",
    "time travelers from the future",
    "the CIA"
};

char *motives[NUM_MOTIVES] = {
    "to control the population",
    "to gain unlimited power",
    "to hide the truth from humanity",
    "to steal our resources",
    "to prevent us from evolving"
};

void generateTheory(int depth, char *theory) {
    if (depth == 0) {
        // Base case: Add a random theory
        strcat(theory, randomElement(theories, NUM_THEORIES));
        return;
    }

    // Recursive case: Build the theory further
    strcat(theory, " and ");
    addFigure(theory);
    strcat(theory, " ");
    addMotive(theory);
    
    // Make recursive calls to build more depth
    generateTheory(depth - 1, theory);
}

void addFigure(char *theory) {
    strcat(theory, randomElement(figures, NUM_FIGURES));
}

void addMotive(char *theory) {
    strcat(theory, randomElement(motives, NUM_MOTIVES));
}

char *generateRandomQuote() {
    const char *quotes[] = {
        "The truth is out there.",
        "What if everything is a lie?",
        "They are watching us.",
        "Stay vigilant, trust no one.",
        "The more you dig, the stranger it gets."
    };
    return randomElement(quotes, 5);
}

char *randomElement(char *arr[], int size) {
    int index = rand() % size;
    return arr[index];
}

int main() {
    srand(time(NULL)); // Seed random number generator
    char theory[MAX_LEN] = "According to [insert source], ";

    // Generate a conspiracy theory with depth up to 3
    generateTheory(3, theory);

    // Print the generated conspiracy theory and a quote
    printf("Generated Conspiracy Theory: %s. \n", theory);
    printf("Quote: %s\n", generateRandomQuote());

    return 0;
}