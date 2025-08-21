//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LEN 256
#define NUM_THEORIES 10
#define NUM_ACTORS 10
#define NUM_ELEMENTS 10

const char *theories[NUM_THEORIES] = {
    "The moon landings were staged by Hollywood using advanced graphics and actor training.",
    "Aliens are controlling the global banking system to keep humanity in debt.",
    "Birds are actually surveillance drones created by a secret government agency.",
    "Cats are an alien species monitoring human behavior for a future invasion.",
    "Every major celebrity is a member of a secret society that plans world events.",
    "The internet is a tool designed to distract the masses from government corruption.",
    "Time travel has been invented, and historical events have been manipulated.",
    "Vaccines contain microchips that track human movements across the globe.",
    "The Earth is flat and the round Earth theory was a mass psychological experiment.",
    "Climate change is a hoax perpetuated by scientists funded by oil companies."
};

const char *actors[NUM_ACTORS] = {
    "a renowned scientist",
    "a former government official",
    "a well-known actor",
    "an influential musician",
    "a retired astronaut",
    "a conspiracy theorist",
    "a tech billionaire",
    "an environmental activist",
    "a psychic medium",
    "a historical author"
};

const char *elements[NUM_ELEMENTS] = {
    "control the weather",
    "manipulate the stock market",
    "influence political elections",
    "create false flag operations",
    "suppress technological advancements",
    "alter human DNA",
    "imbue certain locations with psychic energy",
    "steal public funds for clandestine projects",
    "promote global surveillance practices",
    "disconnect humanity from their true potential"
};

void generate_conspiracy_theory(char *buffer) {
    int theory_index = rand() % NUM_THEORIES;
    int actor_index = rand() % NUM_ACTORS;
    int element_index = rand() % NUM_ELEMENTS;

    sprintf(buffer, "According to %s, %s. They claim that %s.",
            actors[actor_index],
            theories[theory_index],
            elements[element_index]);
}

int main() {
    srand(time(NULL));
    
    char conspiracy[MAX_LEN];
    int number_of_theories = 5; // Generate a specific number of theories
    
    printf("Welcome to the Conspiracy Theory Generator!\n");
    printf("Generating %d unique conspiracy theories...\n\n", number_of_theories);
    
    for (int i = 0; i < number_of_theories; i++) {
        generate_conspiracy_theory(conspiracy);
        printf("Conspiracy Theory %d: %s\n\n", i + 1, conspiracy);
    }
    
    printf("Remember, these are just theories... or are they?\n");
    return 0;
}