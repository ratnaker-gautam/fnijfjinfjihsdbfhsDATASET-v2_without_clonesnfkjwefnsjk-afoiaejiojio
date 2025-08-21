//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_CONSPIRACIES 10
#define MAX_THEORIES 100

typedef struct {
    char *name;
    char *description;
    int probability;
} Conspiracy;

typedef struct {
    char *name;
    char *description;
    int probability;
} Theory;

Conspiracy conspiracies[MAX_CONSPIRACIES] = {
    {"Illuminati", "A secret society that controls world events", 50},
    {"New World Order", "A global government that seeks to dominate the world", 40},
    {"Area 51", "A top-secret military base where aliens are studied", 30},
    {"9/11", "The attacks were an inside job by the US government", 20},
    {"Flat Earth", "The earth is flat and all evidence to the contrary is a hoax", 10}
};

Theory theories[MAX_THEORIES] = {
    {"Chemtrails", "The government is spraying chemicals from planes to control the population", 80},
    {"Moon Landing Hoax", "The moon landing never happened and was faked by the government", 70},
    {"Bigfoot", "A large, hairy, human-like creature that lives in the wilderness", 60},
    {"Lizard People", "Shape-shifting reptilian aliens control world events", 50},
    {"Ancient Astronauts", "Aliens visited Earth in ancient times and influenced human culture", 40}
};

void generate_conspiracy() {
    int i, j;
    Conspiracy *c;
    Theory *t;
    char *name;
    char *description;
    int probability;

    srand(time(NULL));
    i = rand() % MAX_CONSPIRACIES;
    c = &conspiracies[i];

    name = c->name;
    description = c->description;
    probability = c->probability;

    printf("Conspiracy: %s\n", name);
    printf("Description: %s\n", description);

    for (j = 0; j < MAX_THEORIES; j++) {
        t = &theories[j];
        if (t->probability >= probability) {
            printf("Theory: %s\n", t->name);
            printf("Description: %s\n", t->description);
            break;
        }
    }
}

int main() {
    int i;

    for (i = 0; i < MAX_CONSPIRACIES; i++) {
        generate_conspiracy();
    }

    return 0;
}