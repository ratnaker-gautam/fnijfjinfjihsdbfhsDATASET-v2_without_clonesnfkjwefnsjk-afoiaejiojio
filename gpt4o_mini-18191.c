//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TERMS 5
#define MAX_STATEMENTS 10
#define MAX_THEORIES 10

const char *people[MAX_TERMS] = {
    "aliens", "the Illuminati", "lizard people", "big corporations", "the government"
};

const char *locations[MAX_TERMS] = {
    "the moon", "Area 51", "the Bermuda Triangle", "the center of the Earth", "Antarctica"
};

const char *events[MAX_TERMS] = {
    "the first moon landing", "the assassination of JFK", "the rise of the internet", "the COVID-19 pandemic", "the Great Depression"
};

const char *artifacts[MAX_TERMS] = {
    "the Ark of the Covenant", "ancient pyramids", "lost Atlantis", "the philosopher's stone", "the Holy Grail"
};

const char *conditions[MAX_TERMS] = {
    "brain washing", "mind control", "systematic deception", "reverse psychology", "bio-engineering"
};

const char *modes[MAX_TERMS] = {
    "through secret societies", "via mass media", "using advanced technology", "by manipulating public opinion", "with the help of false flags"
};

const char *endings[MAX_TERMS] = {
    "to conceal the truth.", "to control the population.", "for profit.", "to maintain power.", "for their own benefit."
};

void generateTheory(int index) {
    printf("Conspiracy Theory %d:\n", index + 1);
    printf("It is believed that %s are hiding the truth about %s, particularly regarding %s. \n", 
        people[rand() % MAX_TERMS], 
        locations[rand() % MAX_TERMS], 
        events[rand() % MAX_TERMS]);
    printf("This has been linked to %s, which implies there is a hidden agenda %s. \n", 
        artifacts[rand() % MAX_TERMS], 
        modes[rand() % MAX_TERMS]);
    printf("In fact, many believe this is all happening due to %s %s\n\n", 
        conditions[rand() % MAX_TERMS], 
        endings[rand() % MAX_TERMS]);
}

int main() {
    srand(time(NULL));
    
    printf("Welcome to the Conspiracy Theory Generator!\n");
    printf("Generating random conspiracy theories...\n\n");

    for (int i = 0; i < MAX_THEORIES; i++) {
        generateTheory(i);
    }

    return 0;
}