//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Function prototypes
void generateConspiracyTheory(int depth, char *prefix, char *theories[], int size);
void printTheory(char *prefix, char *theory);
char *randomElement(char *array[], int size);

// Conspiracy elements
char *agents[] = {"aliens", "government agents", "reptilians", "the Illuminati", "scientists"};
char *events[] = {"the moon landing", "9/11", "the assassination of JFK", "COVID-19 outbreak", "climate change"};
char *twists[] = {"to control the population", "to hide the truth", "for profit", "as a social experiment", "to distract us from reality"};

int main() {
    srand(time(NULL)); // Seed the random number generator

    int depth = 0;
    char prefix[256] = ""; // Prefix to build the conspiracy theory
    char *theories[] = {
        "They say ",
        "It is believed that ",
        "Conspiracy theorists argue that ",
        "Have you noticed that ",
        "Some people claim that "
    };

    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("Generating a unique conspiracy theory...\n\n");
    
    generateConspiracyTheory(depth, prefix, theories, 5);
    
    return 0;
}

void generateConspiracyTheory(int depth, char *prefix, char *theories[], int size) {
    if (depth > 3) return; // Limit the recursion depth

    // Randomly select a theory prefix and add it to the current prefix
    char *currentTheory = randomElement(theories, size);
    strcat(prefix, currentTheory);

    // Randomly select an element to create the core of the theory
    char *agent = randomElement(agents, sizeof(agents) / sizeof(agents[0]));
    char *event = randomElement(events, sizeof(events) / sizeof(events[0]));
    char *twist = randomElement(twists, sizeof(twists) / sizeof(twists[0]));

    // Construct the conspiracy theory statement
    char theory[512];
    snprintf(theory, sizeof(theory), "%s%s are manipulating %s %s.", prefix, agent, event, twist);

    // Print the theory
    printTheory(prefix, theory);

    // Call the function recursively to deepen the conspiracy
    char newPrefix[256];
    snprintf(newPrefix, sizeof(newPrefix), "%s%s ", prefix, theory);
    generateConspiracyTheory(depth + 1, newPrefix, theories, size);
}

void printTheory(char *prefix, char *theory) {
    printf("%s\n", theory);
}

char *randomElement(char *array[], int size) {
    return array[rand() % size];
}