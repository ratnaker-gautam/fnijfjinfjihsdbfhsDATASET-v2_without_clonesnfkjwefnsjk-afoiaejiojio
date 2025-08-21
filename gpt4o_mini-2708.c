//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 10
#define MAX_ELEMENTS 5

const char *agents[] = {
    "lizard people",
    "the Illuminati",
    "aliens",
    "big pharmaceutical companies",
    "secret government organizations"
};

const char *actions[] = {
    "control the weather",
    "manipulate our thoughts",
    "monitor our conversations",
    "suppress medical advancements",
    "alter historical records"
};

const char *subjects[] = {
    "the COVID-19 pandemic",
    "climate change",
    "9/11",
    "the moon landing",
    "the assassination of JFK"
};

const char *locations[] = {
    "Area 51",
    "the Bermuda Triangle",
    "the Vatican",
    "the deep web",
    "our own backyards"
};

const char *consequences[] = {
    "to maintain power over us",
    "to prevent us from discovering the truth",
    "to create a new world order",
    "to harvest our energy",
    "to exploit our fears"
};

char* generate_conspiracy_theory() {
    static char theory[256];

    // Randomly select elements from predefined arrays
    const char *agent = agents[rand() % (sizeof(agents) / sizeof(agents[0]))];
    const char *action = actions[rand() % (sizeof(actions) / sizeof(actions[0]))];
    const char *subject = subjects[rand() % (sizeof(subjects) / sizeof(subjects[0]))];
    const char *location = locations[rand() % (sizeof(locations) / sizeof(locations[0]))];
    const char *consequence = consequences[rand() % (sizeof(consequences) / sizeof(consequences[0]))];

    // Construct the conspiracy theory
    snprintf(theory, sizeof(theory), "It is believed that %s %s regarding %s at %s %s.", agent, action, subject, location, consequence);
    
    return theory;
}

int main() {
    srand(time(NULL)); // Seed random number generator

    printf("Welcome to the Conspiracy Theory Generator!\n");
    printf("Generating some wild theories...\n\n");

    for (int i = 0; i < MAX_THEORIES; i++) {
        // Generate and print a random conspiracy theory
        printf("Theory %d: %s\n", i + 1, generate_conspiracy_theory());
    }

    return 0;
}