//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CONSPIRACIES 10
#define WORDS_PER_THEORY 5

typedef struct {
    char name[30];
    char theory[100];
} Conspiracy;

Conspiracy theories[NUM_CONSPIRACIES] = {
    {"The New World Order", "They control the world's governments, economy, and media."},
    {"The Moon Landing Hoax", "The moon landing was faked in a Hollywood studio."},
    {"The Lizard People", "Aliens have taken over world governments and live among us."},
    {"The Illuminati", "A secret society that controls world events."},
    {"The Flat Earth", "The Earth is not a sphere, but a flat disc."},
    {"The Reptilian Agenda", "Reptilian beings control human history."},
    {"The Chemtrails", "Chemtrails are used for mind control and weather manipulation."},
    {"The Freemasons", "A secret society that controls the world's destiny."},
    {"The Rothschilds", "The Rothschild family controls the world's economy."},
    {"The Alien Autopsy", "An authentic alien autopsy video was leaked in 1995."}
};

void printTheory(Conspiracy c) {
    printf("\n%s:\n%s\n", c.name, c.theory);
}

int main() {
    srand(time(NULL));
    Conspiracy chosenTheory;

    printf("Ada's Oracle of Mysteries\n");

    while (1) {
        int index = rand() % NUM_CONSPIRACIES;
        strcpy(chosenTheory.name, theories[index].name);
        strcpy(chosenTheory.theory, theories[index].theory);

        printTheory(chosenTheory);

        printf("\nPress any key to receive another theory...\n");
        getchar();
        system("clear"); // For Linux systems
        //system("cls");   // For Windows systems
    }

    return 0;
}