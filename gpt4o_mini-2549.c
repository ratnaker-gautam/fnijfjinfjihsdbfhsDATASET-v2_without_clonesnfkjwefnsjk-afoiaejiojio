//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_WORDS 20

// Structure to hold parts of the conspiracy theory
typedef struct {
    const char *subjects[MAX_WORDS];
    const char *connections[MAX_WORDS];
    const char *agents[MAX_WORDS];
    const char *locations[MAX_WORDS];
} TheoryComponents;

// Function to generate a random index
int randIndex(int max) {
    return rand() % max;
}

// Function to create a conspiracy theory
void generateTheory(TheoryComponents *components) {
    printf("Conspiracy Theory:\n");
    printf("Did you know that %s is actually linked to %s? \n", 
           components->subjects[randIndex(MAX_WORDS)], 
           components->connections[randIndex(MAX_WORDS)]);
    printf("It's all orchestrated by %s who are hiding in %s! \n\n", 
           components->agents[randIndex(MAX_WORDS)], 
           components->locations[randIndex(MAX_WORDS)]);
}

int main() {
    srand(time(0)); // Seed for randomness

    TheoryComponents components = {
        .subjects = {
            "aliens", "the government", "the Illuminati", 
            "the moon landing", "reptiles", "Bigfoot", 
            "the Loch Ness monster", "vaccines", "Hollywood", 
            "5G technology", "QAnon", "the Flat Earth Society", 
            "secret societies", "time travelers", "AI", "robots",
            "the Titanic", "climate change activists", "ghosts", 
            "Elon Musk"
        },
        .connections = {
            "the underground tunnels", "the media", 
            "ancient civilizations", "time travel", 
            "artificial intelligence", "the stock market", 
            "major corporations", "secret experiments", 
            "the pharmaceutical industry", "the New World Order",
            "the pyramids", "UFO sightings", "chemical warfare", 
            "psychic powers", "parallel universes", 
            "mass surveillance", "weather control", 
            "artistic censorship", "reality television"
        },
        .agents = {
            "lizard people", "the CIA", "NSA agents", 
            "doppelgängers", "time travelers", "a rogue AI", 
            "spiritual leaders", "scientists", "secret hackers", 
            "influencers", "the Royal Family", "financial elites", 
            "aliens", "mysterious benefactors", "ghosts", 
            "government spies", "whistleblowers", "futurists", 
            "blindfolded monks", "hacktivists"
        },
        .locations = {
            "Area 51", "the Bermuda Triangle", "the Vatican", 
            "the North Pole", "the moon", "an abandoned factory", 
            "underground bunkers", "hidden bases", "Tartaria", 
            "the lost city of Atlantis", "a remote mountain", 
            "a forgotten library", "one of the Seven Wonders", 
            "a high-security lab", "the depths of the ocean", 
            "the heart of the jungle", "a small town in Ohio", 
            "your backyard", "the Dark Web", "an unmarked plane"
        }
    };

    // Generate a set of random conspiracy theories
    for (int i = 0; i < MAX_THEORIES; i++) {
        generateTheory(&components);
    }

    return 0;
}