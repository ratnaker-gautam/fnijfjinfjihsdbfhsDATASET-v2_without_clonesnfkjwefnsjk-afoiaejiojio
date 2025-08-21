//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_FACTORS 5
#define MAX_NAMES 15
#define MAX_EVENTS 10

const char *names[MAX_NAMES] = {
    "the moon landing",
    "the establishment of the Bilderberg Group",
    "the FDA's approval of artificial sweeteners",
    "the disappearance of Amelia Earhart",
    "the existence of Area 51",
    "planet X",
    "the Roswell incident",
    "Bigfoot",
    "the assassination of JFK",
    "the rise of AI technologies",
    "the COVID-19 pandemic",
    "the global warming narrative",
    "the 5G rollout",
    "the flat Earth theory",
    "the Bermuda Triangle"
};

const char *factors[MAX_FACTORS] = {
    "secret government agencies",
    "ancient alien civilizations",
    "corporate interests",
    "occult societies",
    "the mainstream media"
};

const char *events[MAX_EVENTS] = {
    "to distract us from reality",
    "to control the population",
    "for profit",
    "as part of a global agenda",
    "to suppress the truth"
};

// Function to generate a random conspiracy theory
void generate_conspiracy_theory() {
    int name_index = rand() % MAX_NAMES;
    int factor_index = rand() % MAX_FACTORS;
    int event_index = rand() % MAX_EVENTS;

    printf("Conspiracy Theory: %s was staged by %s %s.\n",
           names[name_index],
           factors[factor_index],
           events[event_index]);
}

// Function to generate multiple conspiracy theories
void generate_multiple_theories(int count) {
    printf("\n--- Random Conspiracy Theories ---\n");
    for (int i = 0; i < count; ++i) {
        generate_conspiracy_theory();
    }
}

int main() {
    srand(time(0)); // Seed the random number generator

    int theory_count = 5; // Default number of theories to generate
    char input[10];

    // Prompt user for the number of theories
    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("How many theories would you like to generate? (Default is 5): ");
    fgets(input, sizeof(input), stdin);
    if (strlen(input) > 1) {
        theory_count = atoi(input);
    }

    if (theory_count <= 0 || theory_count > 100) {
        printf("Invalid number! Generating default count of 5 theories.\n");
        theory_count = 5;
    }

    generate_multiple_theories(theory_count);

    return 0;
}