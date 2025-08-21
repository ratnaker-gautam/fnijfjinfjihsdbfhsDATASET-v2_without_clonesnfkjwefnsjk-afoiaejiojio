//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CONSPIRACY_THEORIES 50

struct ConspiracyTheory {
    char name[50];
    char description[200];
};

void generateRandomConspiracyTheory(struct ConspiracyTheory* theory) {
    srand(time(NULL));
    int index;

    // Pick a random theory type
    index = rand() % 5;
    switch (index) {
        case 0:
            strcpy(theory->name, "Flat Earth Theory");
            strcpy(theory->description, "The belief that the Earth is flat, despite overwhelming evidence to the contrary.");
            break;
        case 1:
            strcpy(theory->name, "Moon Landing Hoax Theory");
            strcpy(theory->description, "The belief that the Apollo moon landings were faked by the U.S. government.");
            break;
        case 2:
            strcpy(theory->name, "9/11 Conspiracy Theory");
            strcpy(theory->description, "The belief that the September 11 attacks were orchestrated by the U.S. government.");
            break;
        case 3:
            strcpy(theory->name, "Illuminati Theory");
            strcpy(theory->description, "The belief that a secret society known as the Illuminati controls world events and governments.");
            break;
        case 4:
            strcpy(theory->name, "Lizard People Theory");
            strcpy(theory->description, "The belief that shape-shifting reptilian aliens control world events and governments.");
            break;
    }
}

int main() {
    struct ConspiracyTheory theory;
    int i;

    for (i = 0; i < NUM_CONSPIRACY_THEORIES; i++) {
        generateRandomConspiracyTheory(&theory);
        printf("Conspiracy Theory #%d:\n", i+1);
        printf("Name: %s\n", theory.name);
        printf("Description: %s\n\n", theory.description);
    }

    return 0;
}