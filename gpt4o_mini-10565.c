//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_TOPICS 10
#define MAX_PHRASES 10

// Topics for the conspiracy theories
const char *topics[MAX_TOPICS] = {
    "aliens", 
    "Bigfoot", 
    "the Illuminati", 
    "time travel", 
    "government mind control", 
    "flat earth", 
    "UFO sightings", 
    "crop circles", 
    "ancient astronauts", 
    "mermaids"
};

// Phrases to create conspiracy theories
const char *phrases[MAX_PHRASES] = {
    "are actually working together to hide the truth.",
    "have infiltrated our society through popular media.",
    "are secretly communicating with each other through the internet.",
    "are responsible for the increase in unexplained phenomena.",
    "are using us as lab rats for their experiments.",
    "have been here since the dawn of humanity.",
    "want to control our minds through subliminal messages.",
    "are manipulating the weather to control populations.",
    "are hiding in plain sight, disguised as celebrities.",
    "know the secrets of the universe but refuse to share."
};

// Function to generate a random conspiracy theory
void generate_theory() {
    int topic_index = rand() % MAX_TOPICS;
    int phrase_index = rand() % MAX_PHRASES;
    
    printf("Conspiracy Theory:\n");
    printf("The %s %s\n", topics[topic_index], phrases[phrase_index]);
}

int main() {
    // Initialize random number generator
    srand(time(NULL));

    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("Thank you for using this program to explore the wonders of the universe!\n\n");

    for (int i = 0; i < MAX_THEORIES; i++) {
        generate_theory();
        printf("\n");
    }

    printf("Remember, the truth may be out there, but so are some wild ideas!\n");
    printf("Thank you for being curious and open-minded, have a great day!\n");

    return 0;
}