//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Conspiracy Theory Struct
typedef struct {
    char *theory;
    int probability;
} ConspiracyTheory;

// Conspiracy Theory Database
ConspiracyTheory db[] = {
    {"The moon landing was faked!", 5},
    {"The Illuminati controls the world!", 8},
    {"The U.S. government invented AIDS!", 3},
    {"Bigfoot is a government experiment!", 7},
    {"Elvis is still alive and living in a mansion in Kansas!", 2},
    {"The pyramids were built by aliens!", 9},
    {"The Loch Ness Monster is a giant snake!", 4},
    {"The Earth is flat!", 1},
    {"The U.S. government staged the 9/11 attacks!", 6},
    {"The Freemasons control the world's finances!", 5}
};

int main() {
    srand(time(NULL)); // Seed RNG with current time

    // Generate a random number between 0 and the number of theories in the database
    int randomIndex = rand() % (sizeof(db) / sizeof(ConspiracyTheory));

    // Print the selected conspiracy theory and its probability
    printf("Theorist 3000 has detected the following conspiracy theory:\n");
    printf("%s\n", db[randomIndex].theory);
    printf("Probability: %d%%\n", db[randomIndex].probability);

    return 0;
}

// Function to print a random conspiracy theory from the database with a given probability threshold
void printTheoryAboveProbability(ConspiracyTheory db[], int size, int threshold) {
    int i;
    int count = 0;

    for (i = 0; i < size; i++) {
        if (db[i].probability >= threshold) {
            printf("Theorist 3000 has detected a conspiracy theory with a probability of at least %d%%:\n", threshold);
            printf("%s\n", db[i].theory);
            count++;
        }
    }

    if (count == 0) {
        printf("Theorist 3000 could not find a conspiracy theory with a probability of at least %d%%.\n", threshold);
    }
}

// Function to print all conspiracy theories in the database
void printAllTheories(ConspiracyTheory db[], int size) {
    int i;

    printf("Theorist 3000 has detected the following conspiracy theories:\n");

    for (i = 0; i < size; i++) {
        printf("%d. %s\n", i+1, db[i].theory);
    }
}