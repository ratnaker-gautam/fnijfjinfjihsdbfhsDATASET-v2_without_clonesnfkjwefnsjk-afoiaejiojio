//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_SATELLITES 25
#define NUM_UFOS 10
#define NUM_CELESTIAL_ALIGNMENTS 3
#define MIN_PROBABILITY 0.01
#define MAX_PROBABILITY 0.99

typedef struct {
    int satellites;
    int ufos;
    int celestial_alignments;
    double probability;
} InvasionData;

void calculate_probability_recursive(InvasionData *data, double base_probability);

int main() {
    srand(time(NULL));

    InvasionData invasion_data = {.satellites = NUM_SATELLITES, .ufos = NUM_UFOS, .celestial_alignments = NUM_CELESTIAL_ALIGNMENTS, .probability = MIN_PROBABILITY};

    calculate_probability_recursive(&invasion_data, MAX_PROBABILITY);

    printf("The probability of an alien invasion is: %.2f\n", invasion_data.probability);

    return 0;
}

void calculate_probability_recursive(InvasionData *data, double base_probability) {
    if (data->satellites > 0) {
        data->probability += base_probability * 0.1;
        calculate_probability_recursive(data, base_probability * 0.9);
    }

    if (data->ufos > 0) {
        data->probability += base_probability * 0.2;
        calculate_probability_recursive(data, base_probability * 0.8);
    }

    if (data->celestial_alignments > 0) {
        data->probability += base_probability * 0.3;
        calculate_probability_recursive(data, base_probability * 0.7);
    }

    if (data->probability >= MAX_PROBABILITY) {
        printf("Alien invasion imminent!\n");
        exit(1);
    }
}