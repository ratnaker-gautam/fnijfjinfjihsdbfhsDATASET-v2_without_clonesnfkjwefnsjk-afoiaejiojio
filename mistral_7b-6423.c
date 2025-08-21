//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define COLOR_RESET "\033[0m"
#define COLOR_GREEN "\033[32m"
#define COLOR_RED "\033[31m"
#define COLOR_YELLOW "\033[33m"
#define COLOR_BLUE "\033[34m"

typedef struct {
    char *theory;
    int probability;
} ConspiracyTheory;

void conspiracy_theory_generator(int num_theories) {
    srand(time(NULL));

    ConspiracyTheory theories[5] = {
        {.theory = "The moon landing was faked!", .probability = 20},
        {.theory = "The government is hiding alien life!", .probability = 30},
        {.theory = "Bigfoot is real and the government knows it!", .probability = 10},
        {.theory = "The Illuminati controls the world!", .probability = 40},
        {.theory = "Reptiles are secretly ruling the earth!", .probability = 10}
    };

    int total_probability = 0;
    int i, index;

    for (i = 0; i < num_theories; i++) {
        total_probability += theories[i].probability;
    }

    index = rand() % total_probability;

    int current_probability = 0;
    for (i = 0; i < num_theories; i++) {
        current_probability += theories[i].probability;
        if (index < current_probability) {
            printf("%s%s%s\n", COLOR_YELLOW, theories[i].theory, COLOR_RESET);
            break;
        }
    }

    int j;
    for (j = 0; j < num_theories; j++) {
        if (j != i) {
            printf("%s%s%s %%s%%s\n", COLOR_GREEN, "But wait, there's more!", COLOR_RESET);
            printf("%s%s%s\n", COLOR_BLUE, theories[j].theory, COLOR_RESET);
        }
    }
}

int main() {
    conspiracy_theory_generator(5);
    return 0;
}