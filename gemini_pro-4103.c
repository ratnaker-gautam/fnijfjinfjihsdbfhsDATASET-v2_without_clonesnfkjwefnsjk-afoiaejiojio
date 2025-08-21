//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 100

// Array of conspiracy theory topics
char *topics[] = {
    "9/11 Truth Movement",
    "Area 51",
    "Bigfoot",
    "Chemtrails",
    "Flat Earth",
    "Illuminati",
    "JFK Assassination",
    "Loch Ness Monster",
    "Moon Landing Hoax",
    "New World Order",
    "Roswell UFO Incident",
    "Vaccination Conspiracy",
    "World War II Secret Alliances"
};

// Array of conspiracy theory evidence types
char *evidence_types[] = {
    "Eyewitness testimony",
    "Government documents",
    "Media reports",
    "Physical evidence",
    "Scientific research"
};

// Array of conspiracy theory perpetrators
char *perpetrators[] = {
    "The government",
    "The Illuminati",
    "Big corporations",
    "The media",
    "Aliens"
};

// Function to generate a random conspiracy theory
void generate_conspiracy_theory(char *theory, int len) {
    // Get a random topic
    int topic_index = rand() % (sizeof(topics) / sizeof(topics[0]));
    strcpy(theory, topics[topic_index]);

    // Get a random evidence type
    int evidence_type_index = rand() % (sizeof(evidence_types) / sizeof(evidence_types[0]));
    strcat(theory, " is a hoax that is being covered up by ");
    strcat(theory, evidence_types[evidence_type_index]);

    // Get a random perpetrator
    int perpetrator_index = rand() % (sizeof(perpetrators) / sizeof(perpetrators[0]));
    strcat(theory, " by ");
    strcat(theory, perpetrators[perpetrator_index]);
}

// Function to print a conspiracy theory
void print_conspiracy_theory(char *theory) {
    printf("%s\n", theory);
}

// Main function
int main() {
    srand(time(NULL));

    // Get a random number of conspiracy theories to generate
    int num_theories = rand() % 10 + 1;

    // Generate and print the conspiracy theories
    for (int i = 0; i < num_theories; i++) {
        char theory[MAX_LEN];
        generate_conspiracy_theory(theory, MAX_LEN);
        print_conspiracy_theory(theory);
    }

    return 0;
}