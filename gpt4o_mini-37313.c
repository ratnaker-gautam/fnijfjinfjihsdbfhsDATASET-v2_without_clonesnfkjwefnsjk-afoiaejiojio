//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define NUM_THEMES 5
#define NUM_ELEMENTS 5
#define NUM_PLACES 5
#define NUM_GROUPS 5

const char *themes[NUM_THEMES] = {
    "aliens",
    "time travel",
    "government secrecy",
    "corporate manipulation",
    "hidden dimensions"
};

const char *elements[NUM_ELEMENTS] = {
    "mind control",
    "geoengineering",
    "cryptocurrency schemes",
    "ancient artifacts",
    "surveillance technology"
};

const char *places[NUM_PLACES] = {
    "Area 51",
    "The Bermuda Triangle",
    "The Vatican",
    "Las Vegas",
    "Antarctica"
};

const char *groups[NUM_GROUPS] = {
    "Illuminati",
    "Freemasons",
    "Reptilian overlords",
    "The Council of Nine",
    "Skull and Bones"
};

void randomize_array(const char *array[], int size) {
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        const char *temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

void generate_conspiracy_theory(char *theory) {
    char theme[50], element[50], place[50], group[50];
    
    strcpy(theme, themes[rand() % NUM_THEMES]);
    strcpy(element, elements[rand() % NUM_ELEMENTS]);
    strcpy(place, places[rand() % NUM_PLACES]);
    strcpy(group, groups[rand() % NUM_GROUPS]);

    sprintf(theory, "The truth about %s is that it's all a cover for %s, implemented by %s at %s!",
            theme, element, group, place);
}

int main() {
    srand(time(NULL));
    char theory[MAX_LINE_LENGTH];
    int num_theories = 10;
    
    printf("Welcome to the Conspiracy Theory Generator!\n");
    printf("Generating %d random conspiracy theories...\n\n", num_theories);
    
    for (int i = 0; i < num_theories; i++) {
        generate_conspiracy_theory(theory);
        printf("Theory %d: %s\n", i + 1, theory);
    }
    
    return 0;
}