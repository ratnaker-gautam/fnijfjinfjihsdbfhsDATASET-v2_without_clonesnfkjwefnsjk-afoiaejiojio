//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LENGTH 256
#define MAX_THEORIES 10

// Struct to hold various parts of a theory
typedef struct {
    char subject[MAX_LENGTH];
    char action[MAX_LENGTH];
    char organization[MAX_LENGTH];
    char location[MAX_LENGTH];
    char outcome[MAX_LENGTH];
} ConspiracyTheory;

// Function prototypes
void generateRandomTheory(ConspiracyTheory *theory);
void printTheory(const ConspiracyTheory *theory);

// Main function
int main() {
    srand(time(NULL));

    ConspiracyTheory theories[MAX_THEORIES];

    // Generate multiple conspiracy theories
    for(int i = 0; i < MAX_THEORIES; i++) {
        generateRandomTheory(&theories[i]);
    }

    // Print all generated theories
    printf("Generated Conspiracy Theories:\n\n");
    for(int i = 0; i < MAX_THEORIES; i++) {
        printTheory(&theories[i]);
        printf("\n");
    }

    return 0;
}

// Generate random conspiracy theory
void generateRandomTheory(ConspiracyTheory *theory) {
    const char *subjects[] = {
        "Cats",
        "Pizza",
        "The Moon",
        "Time Travel",
        "Aliens",
        "Birds",
        "Flowers",
        "Technology",
        "The Internet",
        "Weather"
    };

    const char *actions[] = {
        "control",
        "monitor",
        "influence",
        "communicate with",
        "observe",
        "hijack",
        "collaborate with",
        "experiment on",
        "assassinate",
        "manipulate"
    };

    const char *organizations[] = {
        "The Illuminati",
        "Big Tech Corporations",
        "Government Agencies",
        "The Secret Society of Garden Gnomes",
        "World Leaders",
        "Mysterious Scientists",
        "Extraterrestrial Beings",
        "Ancient Cults",
        "A Secret Coalition of Cats",
        "The French Conspiracy Council"
    };

    const char *locations[] = {
        "in a hidden lair",
        "under the sea",
        "at the North Pole",
        "beneath the Eiffel Tower",
        "in a secret base on the Moon",
        "inside your WiFi router",
        "in the backyard",
        "in the heart of the Amazon",
        "inside the Bermuda Triangle",
        "in your neighbor's garage"
    };

    const char *outcomes[] = {
        "to bring chaos",
        "for global domination",
        "to achieve immortality",
        "to manipulate time",
        "in order to control people's minds",
        "for ultimate power",
        "to create a new world order",
        "to terraform Mars",
        "to revive dinosaurs",
        "because they're really just holograms"
    };

    // Randomly select components from the lists
    strcpy(theory->subject, subjects[rand() % (sizeof(subjects) / sizeof(subjects[0]))]);
    strcpy(theory->action, actions[rand() % (sizeof(actions) / sizeof(actions[0]))]);
    strcpy(theory->organization, organizations[rand() % (sizeof(organizations) / sizeof(organizations[0]))]);
    strcpy(theory->location, locations[rand() % (sizeof(locations) / sizeof(locations[0]))]);
    strcpy(theory->outcome, outcomes[rand() % (sizeof(outcomes) / sizeof(outcomes[0]))]);
}

// Print the conspiracy theory in a peaceful style
void printTheory(const ConspiracyTheory *theory) {
    printf("%s are secretly known to %s by %s %s, %s.\n",
           theory->subject,
           theory->action,
           theory->organization,
           theory->location,
           theory->outcome);
}