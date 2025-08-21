//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_THEORIES 1000

typedef struct {
    char *name;
    char *description;
    int probability;
} Theory;

Theory theories[MAX_THEORIES];
int num_theories;

void generate_theories() {
    srand(time(NULL));
    num_theories = 0;

    theories[num_theories++] = (Theory) {
       .name = "The Great Simulation",
       .description = "We are all just characters in a highly advanced computer simulation created by an unknown entity.",
       .probability = 50
    };

    theories[num_theories++] = (Theory) {
       .name = "The Lizard People",
       .description = "A secret race of reptilian humanoids controls world governments and major corporations.",
       .probability = 30
    };

    // Add more theories here...
}

void print_theory(Theory theory) {
    printf("Name: %s\n", theory.name);
    printf("Description: %s\n", theory.description);
    printf("Probability: %d%%\n\n", theory.probability);
}

void print_all_theories() {
    for (int i = 0; i < num_theories; i++) {
        print_theory(theories[i]);
    }
}

int main() {
    generate_theories();
    print_all_theories();

    return 0;
}