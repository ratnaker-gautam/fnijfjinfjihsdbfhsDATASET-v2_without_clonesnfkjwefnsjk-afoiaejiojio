//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LINES 10
#define MAX_LENGTH 200
#define NUM_THEORIES 6

const char *topics[] = {
    "aliens",
    "government",
    "big pharmaceutical companies",
    "money laundering",
    "fashion industry",
    "fast food"
};

const char *claims[] = {
    "are actually run by time travelers.",
    "created the internet to control our minds.",
    "are conspiring with aliens to make the perfect burger.",
    "funnel cash into deep-space explorations.",
    "have discovered a way to clone humans for data theft.",
    "are using holograms to distract us from their real agenda."
};

const char *dangers[] = {
    "This could lead to a world where nothing is real.",
    "We could be living in a simulation designed by profit-driven entities.",
    "If this is true, we are all living in the matrix.",
    "The implications challenge our understanding of reality.",
    "This might explain why your phone is always listening.",
    "Next thing we know, we'll all be working for android overlords."
};

const char *solutions[] = {
    "Start a grassroots movement to raise awareness.",
    "Undertake a personal research project with social media.",
    "We need to get together and write a manifesto.",
    "Stop consuming mainstream media immediately.",
    "Buy tinfoil hats in bulk for protection.",
    "Host secret underground meetings to discuss."
};

void generate_theory(char *theory) {
    char line1[MAX_LENGTH];
    char line2[MAX_LENGTH];
    char line3[MAX_LENGTH];

    sprintf(line1, "Topic: %s %s", topics[rand() % NUM_THEORIES], claims[rand() % NUM_THEORIES]);
    sprintf(line2, "Danger: %s", dangers[rand() % NUM_THEORIES]);
    sprintf(line3, "Solution: %s", solutions[rand() % NUM_THEORIES]);

    snprintf(theory, MAX_LENGTH, "%s\n%s\n%s\n\n", line1, line2, line3);
}

int main() {
    srand(time(NULL));

    char conspiracy_theories[MAX_LINES][MAX_LENGTH];
    printf("Welcome to the Conspiracy Theory Generator!\n");
    printf("Generating random theories...\n");

    for (int i = 0; i < MAX_LINES; i++) {
        generate_theory(conspiracy_theories[i]);
    }

    printf("Here are your generated theories:\n");
    for (int i = 0; i < MAX_LINES; i++) {
        printf("%s", conspiracy_theories[i]);
    }

    printf("Remember, knowledge is power, but ignorance is sometimes bliss!\n");
    return 0;
}