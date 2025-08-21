//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 10
#define MAX_LENGTH 256

// Function to generate a random adjective
const char* random_adjective() {
    const char* adjectives[] = {
        "secret", "hidden", "ancient", "mysterious", "unknown",
        "classified", "dangerous", "elusive", "unseen", "powerful"
    };
    return adjectives[rand() % (sizeof(adjectives) / sizeof(adjectives[0]))];
}

// Function to generate a random noun
const char* random_noun() {
    const char* nouns[] = {
        "government", "Illuminati", "aliens", "lizard people", "COVID-19",
        "big tech", "media", "scientists", "pharmaceutical companies", "bankers"
    };
    return nouns[rand() % (sizeof(nouns) / sizeof(nouns[0]))];
}

// Function to generate a random verb
const char* random_verb() {
    const char* verbs[] = {
        "control", "manipulate", "monitor", "enslave", "broadcast",
        "deploy", "alter", "shape", "suppress", "falsify"
    };
    return verbs[rand() % (sizeof(verbs) / sizeof(verbs[0]))];
}

// Function to generate a random object of conspiracy
const char* random_object() {
    const char* objects[] = {
        "the weather", "time", "human memory", "social media", "food supply",
        "vaccination", "energy sources", "digital currencies", "healthcare",
        "internet access"
    };
    return objects[rand() % (sizeof(objects) / sizeof(objects[0]))];
}

// Function to concatenate conspiracy theory parts
void generate_conspiracy_theory(char* theory) {
    snprintf(theory, MAX_LENGTH, "The %s %s claims that %s %s the %s.",
             random_adjective(), random_noun(),
             random_noun(), random_verb(),
             random_object());
}

// Main function to run the conspiracy theory generator
int main() {
    srand(time(NULL)); // Seed the random number generator
    char theories[MAX_THEORIES][MAX_LENGTH];

    // Generate multiple conspiracy theories
    for (int i = 0; i < MAX_THEORIES; i++) {
        generate_conspiracy_theory(theories[i]);
    }

    // Print generated conspiracy theories
    printf("Generated Conspiracy Theories:\n");
    for (int i = 0; i < MAX_THEORIES; i++) {
        printf("%d: %s\n", i + 1, theories[i]);
    }

    return 0;
}