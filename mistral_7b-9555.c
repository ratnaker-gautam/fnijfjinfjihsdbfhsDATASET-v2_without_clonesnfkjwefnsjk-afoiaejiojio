//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BASE_FREQUENCY 37.5
#define BAND_WIDTH 1.3
#define NUM_BANDS 4
#define MIN_THRESHOLD 5.2
#define MAX_THRESHOLD 6.8

typedef struct {
    float low;
    float high;
} Band;

Band bands[NUM_BANDS] = {
    {BASE_FREQUENCY - (BAND_WIDTH / 2), BASE_FREQUENCY + (BAND_WIDTH / 2)},
    {BASE_FREQUENCY * 2 - (BAND_WIDTH / 2), BASE_FREQUENCY * 2 + (BAND_WIDTH / 2)},
    {BASE_FREQUENCY * 3 - (BAND_WIDTH / 2), BASE_FREQUENCY * 3 + (BAND_WIDTH / 2)},
    {BASE_FREQUENCY * 4 - (BAND_WIDTH / 2), BASE_FREQUENCY * 4 + (BAND_WIDTH / 2)}
};

float zetan_noise(void) {
    static int seed = 0;

    if (seed == 0) {
        srand(time(NULL));
        seed = rand();
    }

    float r = (rand() & 0xFFFF) / (float) 0xFFFF;
    return r * (1.0 / (RAND_MAX / (MAX_THRESHOLD - MIN_THRESHOLD) + 1.0));
}

int main(void) {
    int i;
    float sum = 0.0;

    printf("Alien Invasion Probability Calculator\n");
    printf("------------------------------------\n");

    for (i = 0; i < NUM_BANDS; i++) {
        float band_width = bands[i].high - bands[i].low;
        float band_center = (bands[i].low + bands[i].high) / 2.0;
        float band_integral = zetan_noise() * band_width;
        sum += band_integral;
        printf("Band %d: Center Frequency %.2fMHz, Bandwidth %.2fMHz, Integral %.2f\n", i + 1, band_center, band_width, band_integral);
    }

    float probability = sum / (NUM_BANDS * (MAX_THRESHOLD - MIN_THRESHOLD));

    if (probability > 0.5) {
        printf("\nAlien invasion imminent (%.2f)\n", probability);
    } else {
        printf("\nAlien invasion unlikely (%.2f)\n", probability);
    }

    return 0;
}