//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_THEORIES 10

typedef struct {
    char theory[100];
    int probability;
} ConspiracyTheory;

ConspiracyTheory theories[NUM_THEORIES] = {
    {"The moon landing was faked.", 30},
    {"The Illuminati controls the world.", 45},
    {"9/11 was an inside job.", 25},
    {"Bigfoot is a government experiment.", 10},
    {"Elon Musk is an alien.", 5},
    {"The flat earth theory is true.", 1},
    {"The CIA invented AIDS.", 2},
    {"The moon is made of cheese.", 0.5},
    {"The U.S. government created COVID-19.", 0.1},
    {"The pyramids were built by aliens.", 0.05}
};

void seed_rng() {
    time_t t;
    srand((unsigned)time(&t));
}

int main() {
    int i;
    ConspiracyTheory current_theory;
    double random_number;
    seed_rng();

    printf("Tonight, as I gaze upon the stars, I cannot help but wonder...\n");
    printf("What dark secrets does the universe hold? What hidden truths\n");
    printf("conspire to keep us in the dark? Let us consult the oracle.\n");

    random_number = rand() / (double)RAND_MAX;

    for (i = 0; i < NUM_THEORIES; i++) {
        current_theory = theories[i];
        if (random_number < (double)current_theory.probability / 100) {
            printf("\n%s\n", current_theory.theory);
            break;
        }
    }

    printf("The universe has spoken. %s\n", theories[i].theory);
    printf("But remember, dear reader, even the most far-fetched theories\n");
    printf("contain a kernel of truth. Or do they?\n");
    printf("Perhaps the real conspiracy is that we seek answers in the stars\n");
    printf("when the answers lie within ourselves.\n");

    return 0;
}