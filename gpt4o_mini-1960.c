//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 10
#define MAX_CHARACTERS 200

const char *subjects[] = {
    "the moon landing",
    "the government",
    "aliens",
    "Bigfoot",
    "vaccinations",
    "the Illuminati",
    "global warming",
    "secret societies",
    "mind control",
    "the Freemasons"
};

const char *actions[] = {
    "are manipulating",
    "have hidden",
    "are involved in",
    "created",
    "are covering up",
    "have been seen with",
    "are responsible for",
    "secretly plan",
    "are influencing",
    "are in league with"
};

const char *results[] = {
    "to control humanity.",
    "to hide the truth about our origins.",
    "to distract us from real issues.",
    "to create a new world order.",
    "to harvest our brainwaves.",
    "to turn people into drones.",
    "to ensure their reign.",
    "to assert dominance.",
    "to study us as lab rats.",
    "to implement a universal currency."
};

void generate_theory(char *theory) {
    int sub_idx = rand() % (sizeof(subjects) / sizeof(subjects[0]));
    int act_idx = rand() % (sizeof(actions) / sizeof(actions[0]));
    int res_idx = rand() % (sizeof(results) / sizeof(results[0]));

    sprintf(theory, "Theory: %s %s %s", subjects[sub_idx], actions[act_idx], results[res_idx]);
}

void print_theories() {
    char theories[MAX_THEORIES][MAX_CHARACTERS];
    for(int i = 0; i < MAX_THEORIES; i++) {
        generate_theory(theories[i]);
        printf("%s\n", theories[i]);
    }
}

int main() {
    srand(time(0));

    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("Here are some wild conspiracy theories for you:\n");

    print_theories();

    return 0;
}