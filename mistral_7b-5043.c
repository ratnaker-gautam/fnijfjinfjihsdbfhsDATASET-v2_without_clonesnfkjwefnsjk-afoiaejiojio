//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 50
#define MAX_CONSPIRACY_LENGTH 100
#define NUM_NAMES 10
#define NUM_CONSPIRACIES 5

// Function to generate random names
char* generate_random_name() {
    char names[NUM_NAMES][MAX_NAME_LENGTH];
    static char result[MAX_NAME_LENGTH];

    strcpy(names[0], "John Doe");
    strcpy(names[1], "Jane Smith");
    strcpy(names[2], "Mike Johnson");
    strcpy(names[3], "Sarah Brown");
    strcpy(names[4], "Tom Wilson");
    strcpy(names[5], "Emma Davis");
    strcpy(names[6], "Mark Taylor");
    strcpy(names[7], "Oliver Reed");
    strcpy(names[8], "Ava Thompson");
    strcpy(names[9], "Daniel Lee");

    int index = rand() % NUM_NAMES;
    strcpy(result, names[index]);

    return strdup(result);
}

// Function to generate random conspiracies
char* generate_random_conspiracy() {
    char conspiracies[NUM_CONSPIRACIES][MAX_CONSPIRACY_LENGTH];
    static char result[MAX_CONSPIRACY_LENGTH];

    strcpy(conspiracies[0], "The moon landing was faked.");
    strcpy(conspiracies[1], "The Illuminati control the world.");
    strcpy(conspiracies[2], "Reptilians walk among us.");
    strcpy(conspiracies[3], "The government is hiding the truth about aliens.");
    strcpy(conspiracies[4], "The pyramids were built by extraterrestrials.");

    int index = rand() % NUM_CONSPIRACIES;
    strcpy(result, conspiracies[index]);

    return strdup(result);
}

// Function to print a random name and conspiracy theory
void print_random_pair() {
    char* name = generate_random_name();
    char* conspiracy = generate_random_conspiracy();

    printf("%s believes in %s.\n", name, conspiracy);

    free(name);
    free(conspiracy);
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        print_random_pair();
    }

    return 0;
}