//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 10
#define MAX_LENGTH 256

const char *subjects[] = {
    "aliens", "lizard people", "government", "flat Earth", 
    "5G", "big pharma", "vaccines", "the moon landing", 
    "time travelers", "the Illuminati"
};

const char *verbs[] = {
    "control", "manipulate", "observe", "monitor", 
    "influence", "alter", "experiment", "suppress", 
    "deceive", "distract"
};

const char *objects[] = {
    "the weather", "social media", "your dreams", 
    "the food supply", "our thoughts", "the news", 
    "educational systems", "the economy", "history", "our genes"
};

const char *locations[] = {
    "Area 51", "the Bermuda Triangle", "Mount Everest", 
    "the moon", "Antarctica", "deep space", 
    "the internet", "your local coffee shop", 
    "your neighbor's garage", "the pyramids"
};

void generate_conspiracy_theory(char *buffer) {
    // Generate random indices
    int subject_index = rand() % (sizeof(subjects) / sizeof(subjects[0]));
    int verb_index = rand() % (sizeof(verbs) / sizeof(verbs[0]));
    int object_index = rand() % (sizeof(objects) / sizeof(objects[0]));
    int location_index = rand() % (sizeof(locations) / sizeof(locations[0]));

    // Formulate the conspiracy theory
    snprintf(buffer, MAX_LENGTH, 
             "Did you know that %s %s %s in %s? It's all part of a larger plan!",
             subjects[subject_index],
             verbs[verb_index],
             objects[object_index],
             locations[location_index]);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Array to hold the generated theory
    char theory[MAX_LENGTH];

    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("Press Enter to generate a new theory, or type 'exit' to quit.\n");

    while (1) {
        printf("\n> ");
        char input[10];
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0;  // Remove the newline character

        if (strcmp(input, "exit") == 0) {
            printf("Thanks for playing! Stay curious!\n");
            break;
        }

        generate_conspiracy_theory(theory);
        printf("Here's a wild theory for you: %s\n", theory);
    }

    return 0;
}