//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the conspiracy theory categories
const char *categories[] = {
    "Government",
    "Aliens",
    "Big Business",
    "Celebrities",
    "History",
    "Science",
    "Religion",
    "Technology",
    "Other"
};

// Define the conspiracy theory subjects
const char *subjects[] = {
    "9/11",
    "JFK assassination",
    "Moon landing",
    "Area 51",
    "Loch Ness Monster",
    "Bigfoot",
    "Flat Earth",
    "Illuminati",
    "New World Order",
    "Chemtrails",
    "HAARP"
};

// Define the conspiracy theory verbs
const char *verbs[] = {
    "is",
    "was",
    "has been",
    "is being",
    "was being",
    "will be",
    "will have been",
    "has been being",
    "is having been",
    "was having been",
    "will have been being"
};

// Define the conspiracy theory objects
const char *objects[] = {
    "a government plot",
    "an alien invasion",
    "a corporate conspiracy",
    "a celebrity hoax",
    "a historical cover-up",
    "a scientific fraud",
    "a religious deception",
    "a technological breakthrough",
    "a secret society"
};

// Generate a random conspiracy theory
void generate_conspiracy_theory() {
    // Get a random seed from the system clock
    srand(time(NULL));

    // Select a random category
    int category = rand() % (sizeof(categories) / sizeof(char *));

    // Select a random subject
    int subject = rand() % (sizeof(subjects) / sizeof(char *));

    // Select a random verb
    int verb = rand() % (sizeof(verbs) / sizeof(char *));

    // Select a random object
    int object = rand() % (sizeof(objects) / sizeof(char *));

    // Print the conspiracy theory
    printf("%s %s %s %s\n", categories[category], subjects[subject], verbs[verb], objects[object]);
}

// Main function
int main() {
    // Generate 10 random conspiracy theories
    for (int i = 0; i < 10; i++) {
        generate_conspiracy_theory();
    }

    return 0;
}