//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_ELEMENTS 5
#define MAX_LENGTH 256

const char *subjects[] = {
    "lizard people",
    "bigfoot",
    "the moon landing",
    "aliens",
    "the Illuminati",
    "the Bermuda Triangle",
    "chemtrails",
    "time travelers",
    "secret societies",
    "government surveillance"
};

const char *verbs[] = {
    "control",
    "manipulate",
    "infiltrate",
    "observe",
    "experiment on",
    "mislead",
    "cover-up",
    "brainwash",
    "eliminate",
    "enslave"
};

const char *objects[] = {
    "the weather",
    "the global economy",
    "the media",
    "human consciousness",
    "technology",
    "agriculture",
    "the education system",
    "the healthcare system",
    "the population",
    "our minds"
};

const char *locations[] = {
    "Area 51",
    "the North Pole",
    "the Vatican",
    "the White House",
    "the deepest ocean trenches",
    "hidden underground bases",
    "abandoned warehouses",
    "military installations",
    "ancient pyramids",
    "the dark side of the moon"
};

const char *historical_events[] = {
    "the fall of the Berlin Wall",
    "the assassination of JFK",
    "the sinking of the Titanic",
    "the invention of the internet",
    "World War II",
    "the Industrial Revolution",
    "the Great Depression",
    "the first man on the moon",
    "the discovery of America",
    "the rise of communism"
};

void generate_theory(char *theory) {
    char subject[MAX_LENGTH];
    char verb[MAX_LENGTH];
    char object[MAX_LENGTH];
    char location[MAX_LENGTH];
    char event[MAX_LENGTH];

    // Randomly select elements for the conspiracy theory
    snprintf(subject, MAX_LENGTH, "The %s", subjects[rand() % (sizeof(subjects) / sizeof(subjects[0]))]);
    snprintf(verb, MAX_LENGTH, "%s", verbs[rand() % (sizeof(verbs) / sizeof(verbs[0]))]);
    snprintf(object, MAX_LENGTH, "the %s", objects[rand() % (sizeof(objects) / sizeof(objects[0]))]);
    snprintf(location, MAX_LENGTH, "in %s", locations[rand() % (sizeof(locations) / sizeof(locations[0]))]);
    snprintf(event, MAX_LENGTH, "connecting to %s", historical_events[rand() % (sizeof(historical_events) / sizeof(historical_events[0]))]);

    // Construct the theory
    snprintf(theory, MAX_LENGTH, "%s %s %s %s, %s.", subject, verb, object, location, event);
}

void save_theory(const char *theory, int theory_number) {
    FILE *file;
    char filename[MAX_LENGTH];

    snprintf(filename, MAX_LENGTH, "conspiracy_theory_%d.txt", theory_number);
    file = fopen(filename, "w");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }
    fprintf(file, "%s\n", theory);
    fclose(file);
}

int main() {
    srand(time(NULL));
    char theory[MAX_LENGTH];

    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("Generating %d conspiracy theories...\n", MAX_THEORIES);
    
    for (int i = 1; i <= MAX_THEORIES; i++) {
        generate_theory(theory);
        printf("Theory %d: %s\n", i, theory);
        save_theory(theory, i);
    }

    printf("All theories generated and saved to files.\n");
    return 0;
}