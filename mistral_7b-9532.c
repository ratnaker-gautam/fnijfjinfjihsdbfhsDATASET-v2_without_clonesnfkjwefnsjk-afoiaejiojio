//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CONSPIRACIES 10
#define WORD_COUNT 5

typedef struct {
    char name[50];
    char* words[WORD_COUNT];
} Conspiracy;

void generate_conspiracy(Conspiracy* conspiracy);

int main() {
    Conspiracy conspiracies[MAX_CONSPIRACIES];
    srand(time(NULL));

    printf("Welcome to the C Conspiracy Theory Generator!\n");
    printf("Over the next %d iterations, we will generate %d unique conspiracies.\n", MAX_CONSPIRACIES, WORD_COUNT);

    for (int i = 0; i < MAX_CONSPIRACIES; i++) {
        generate_conspiracy(&conspiracies[i]);
        printf("\n%s:\n", conspiracies[i].name);

        for (int j = 0; j < WORD_COUNT; j++) {
            printf("%s ", conspiracies[i].words[j]);
        }

        printf("\n");
    }

    return 0;
}

void generate_conspiracy(Conspiracy* conspiracy) {
    char* conspiracy_themes[5] = {"New World Order", "Lizard People", "Moon Landing Hoax", "Reptilian Agenda", "Illuminati"};
    char* conspiracy_topics[5][5] = {{"Aliens", "JFK Assassination", "9/11 Attacks", "Chemtrails", "Flat Earth"},
                                     {"Area 51", "Roswell UFO Crash", "Majestic 12", "Project Bluebeam", "Phil Schneider"},
                                     {"Black Helicopters", "Project MKUltra", "The Bermuda Triangle", "CERN", "Skull and Bones"},
                                     {"Haarp Technology", "Project Monarch", "Nibiru", "Solar Warden", "The Vatican"},
                                     {"The Deep State", "QAnon", "The Rothschilds", "The Freemasons", "The Illuminati"}};

    strcpy(conspiracy->name, conspiracy_themes[rand() % 5]);

    for (int i = 0; i < WORD_COUNT; i++) {
        conspiracy->words[i] = malloc(strlen(conspiracy_topics[rand() % 5][rand() % 5]) + 1);
        strcpy(conspiracy->words[i], conspiracy_topics[rand() % 5][rand() % 5]);
    }
}