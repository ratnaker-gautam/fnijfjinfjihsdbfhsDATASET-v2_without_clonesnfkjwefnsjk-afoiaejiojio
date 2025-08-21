//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CONSPIRACY_LENGTH 1000

typedef struct {
    char *name;
    char *description;
    int probability;
} ConspiracyTheory;

ConspiracyTheory theories[] = {
    {"Illuminati", "A secret society that controls world events", 20},
    {"Flat Earth", "The belief that the Earth is flat", 10},
    {"Lizard People", "The theory that shape-shifting reptilian aliens control world politics", 5},
    {"Moon Landing Hoax", "The belief that the Apollo moon landings were faked", 15},
    {"Chemtrails", "The theory that the trails left by airplanes are actually chemicals being sprayed into the atmosphere", 25},
    {"9/11 Inside Job", "The belief that the September 11th terrorist attacks were orchestrated by the US government", 30},
    {"Area 51", "The theory that a secret government facility in Nevada houses extraterrestrial life and technology", 20},
    {"Bigfoot", "The belief in a large, ape-like creature that inhabits forests in North America", 10},
    {"Nostradamus Predictions", "The theory that the 16th-century French astrologer predicted major world events", 15},
    {"Roswell UFO Incident", "The belief that an alien spacecraft crashed in Roswell, New Mexico in 1947", 25}
};

int numTheories = sizeof(theories) / sizeof(ConspiracyTheory);

void generateRandomConspiracyTheory(char *result, int maxLength) {
    int theoryIndex = rand() % numTheories;
    ConspiracyTheory theory = theories[theoryIndex];

    int nameLength = strlen(theory.name);
    int descriptionLength = strlen(theory.description);

    if (nameLength + descriptionLength > maxLength) {
        printf("Error: Conspiracy theory is too long.\n");
        exit(1);
    }

    strncpy(result, theory.name, maxLength - descriptionLength - 1);
    strncat(result, ": ", maxLength - descriptionLength - 1);
    strncat(result, theory.description, maxLength - descriptionLength - 1);
}

int main() {
    srand(time(NULL));

    char result[MAX_CONSPIRACY_LENGTH];

    int numTheoriesToGenerate = 10;

    for (int i = 0; i < numTheoriesToGenerate; i++) {
        generateRandomConspiracyTheory(result, MAX_CONSPIRACY_LENGTH);
        printf("%s\n", result);
    }

    return 0;
}