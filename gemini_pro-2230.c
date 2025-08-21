//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the conspiracy theory topics
char *topics[] = {
    "Aliens",
    "Bigfoot",
    "Chemtrails",
    "Flat Earth",
    "Illuminati",
    "JFK Assassination",
    "Moon Landing Hoax",
    "New World Order",
    "Roswell UFO Incident",
    "9/11 Inside Job",
};

// Define the conspiracy theory verbs
char *verbs[] = {
    "are hiding",
    "are controlling",
    "are behind",
    "are covering up",
    "are manipulating",
    "are planning",
    "are plotting",
    "are responsible for",
    "are manipulating",
    "are financing",
};

// Define the conspiracy theory nouns
char *nouns[] = {
    "the government",
    "the media",
    "the corporations",
    "the banks",
    "the military",
    "the elite",
    "the Illuminati",
    "the aliens",
    "the Bilderberg Group",
    "the Council on Foreign Relations",
};

// Generate a random conspiracy theory
void generate_conspiracy_theory() {
    // Get a random topic
    int topic_index = rand() % (sizeof(topics) / sizeof(char *));
    char *topic = topics[topic_index];

    // Get a random verb
    int verb_index = rand() % (sizeof(verbs) / sizeof(char *));
    char *verb = verbs[verb_index];

    // Get a random noun
    int noun_index = rand() % (sizeof(nouns) / sizeof(char *));
    char *noun = nouns[noun_index];

    // Print the conspiracy theory
    printf("The %s %s %s!", topic, verb, noun);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate 10 conspiracy theories
    for (int i = 0; i < 10; i++) {
        generate_conspiracy_theory();
        printf("\n");
    }

    return 0;
}