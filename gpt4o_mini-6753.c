//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_LENGTH 256

char *characters[] = {
    "the government",
    "aliens",
    "the Illuminati",
    "big corporations",
    "time travelers",
    "AI",
    "secret societies",
    "psychics",
    "celebrities",
    "the media"
};

char *events[] = {
    "the moon landing",
    "the COVID-19 pandemic",
    "the assassination of JFK",
    "the Flat Earth debate",
    "area 51",
    "9/11",
    "climate change",
    "the rise of electric cars",
    "the invention of the internet",
    "the stock market crash"
};

char *locations[] = {
    "the Bermuda Triangle",
    "Antarctica",
    "Area 51",
    "the Vatican",
    "Deep Space",
    "the White House",
    "the pyramids of Giza",
    "the Amazon rainforest",
    "the North Pole",
    "Hollywood"
};

char *objects[] = {
    "the lost city of Atlantis",
    "a mysterious artifact",
    "an ancient manuscript",
    "a secret bunker",
    "a coded message",
    "the Ark of the Covenant",
    "the Philosopher's Stone",
    "a UFO",
    "a time machine",
    "a cryptic painting"
};

char *consequences[] = {
    "control the population",
    "mass manipulation of society",
    "to hide the truth",
    "the end of humanity",
    "world domination",
    "the advancement of their technology",
    "to distract us from reality",
    "to fuel global wars",
    "to prevent a societal uprising",
    "to steal our resources"
};

void generateTheory(char *theory) {
    int charIndex = rand() % (sizeof(characters) / sizeof(characters[0]));
    int eventIndex = rand() % (sizeof(events) / sizeof(events[0]));
    int locIndex = rand() % (sizeof(locations) / sizeof(locations[0]));
    int objIndex = rand() % (sizeof(objects) / sizeof(objects[0]));
    int consIndex = rand() % (sizeof(consequences) / sizeof(consequences[0]));

    sprintf(theory, "Theory: %s orchestrated %s to obtain %s located in %s, aiming to %s.",
            characters[charIndex], events[eventIndex], objects[objIndex], 
            locations[locIndex], consequences[consIndex]);
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    char theory[MAX_LENGTH];

    printf("=== Random Conspiracy Theory Generator ===\n");
    for (int i = 0; i < MAX_THEORIES; i++) {
        generateTheory(theory);
        printf("%s\n", theory);
    }

    return 0;
}