//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_FACTORS 5

typedef struct {
    char name[20];
    float factor;
} Factor;

Factor factors[NUM_FACTORS] = {
    {"Radiation Levels", 0.25f},
    {"Fossil Fuels Consumed", 0.15f},
    {"Population Size", 0.35f},
    {"Satellite Coverage", 0.10f},
    {"Nuclear Weapons Stockpile", 0.15f}
};

float random_float() {
    return (float) rand() / RAND_MAX;
}

float calculate_invasion_probability() {
    float invasion_probability = 0.0f;
    srand(time(NULL));

    for (int i = 0; i < NUM_FACTORS; ++i) {
        float random_value = random_float();
        invasion_probability += factors[i].factor * random_value;
    }

    // Apply post-apocalyptic chaos factor
    invasion_probability *= (1.0f + 0.2f * random_float());

    return invasion_probability;
}

int main() {
    printf("Calculating Alien Invasion Probability...\n");
    float invasion_probability = calculate_invasion_probability();
    printf("Alien Invasion Probability: %.2f\n", invasion_probability);

    if (invasion_probability > 0.5f) {
        printf("RUN FOR YOUR LIFE!\n");
    } else {
        printf("You're safe for now...\n");
    }

    return 0;
}