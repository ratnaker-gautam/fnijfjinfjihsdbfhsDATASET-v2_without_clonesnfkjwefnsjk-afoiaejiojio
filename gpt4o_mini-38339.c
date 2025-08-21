//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 256
#define MAX_THEORIES 10
#define MAX_ELEMENTS 5
#define MAX_AGENTS 5

const char *elements[] = {
    "aliens", "government", "media", "big tech", "pharmaceutical companies",
    "global warming", "scientists", "secret societies", "Hollywood", "AI"
};

const char *agents[] = {
    "Giant robots", "Secret agents", "Ancient aliens", "Time travelers", "Superheroes"
};

const char *actions[] = {
    "are controlling", "are monitoring", "are hiding", "are fabricating", "are manipulating"
};

const char *locations[] = {
    "Area 51", "The moon", "The Bermuda Triangle", "Mount Olympus", "The Internet"
};

const char *consequences[] = {
    "to enslave humanity.", "to create a new world order.", 
    "to suppress innovation.", "to distract us from the truth.", 
    "to cover up their failures."
};

void generate_theory(char *theory) {
    // Select random elements for the conspiracy
    char chosen_elements[MAX_ELEMENTS][MAX_LENGTH];
    int chosen_indices[MAX_ELEMENTS];
    int index;

    // Ensure unique selected elements
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        do {
            index = rand() % (sizeof(elements) / sizeof(elements[0]));
        } while (i > 0 && (chosen_indices[0] == index || 
                           chosen_indices[1] == index || 
                           chosen_indices[2] == index || 
                           chosen_indices[3] == index || 
                           chosen_indices[4] == index));
        chosen_indices[i] = index;
        strcpy(chosen_elements[i], elements[index]);
    }

    // Build the conspiracy theory
    snprintf(theory, MAX_LENGTH, "%s %s %s %s %s %s", 
             agents[rand() % MAX_AGENTS],
             actions[rand() % (sizeof(actions) / sizeof(actions[0]))],
             chosen_elements[0],
             chosen_elements[1],
             locations[rand() % (sizeof(locations) / sizeof(locations[0]))],
             consequences[rand() % (sizeof(consequences) / sizeof(consequences[0]))]);
}

int main() {
    char theory[MAX_LENGTH];
    srand(time(0));  // Seed for random generation

    printf("Welcome to the Random Conspiracy Theory Generator!\n\n");
    printf("Generating your theories...\n\n");
    
    for (int i = 0; i < MAX_THEORIES; i++) {
        generate_theory(theory);
        printf("Theory #%d: %s\n", i + 1, theory);
    }

    printf("\nRemember, the truth is out there!\n");
    return 0;
}