//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define SAMPLE_RATE 44100
#define BUFFER_SIZE 1024
#define PI 3.14159265358979323846

typedef struct {
    int index;
    double frequency;
    double amplitude;
    double phase;
} oscillator_t;

void generate_sine_wave(double* buffer, int buffer_size, double frequency, double amplitude) {
    for (int i = 0; i < buffer_size; i++) {
        double phase = 2 * PI * frequency * i / SAMPLE_RATE;
        buffer[i] = amplitude * sin(phase);
    }
}

int main() {
    srand(time(NULL));

    oscillator_t oscillator;
    oscillator.index = 0;
    oscillator.frequency = 440;
    oscillator.amplitude = 0.5;
    oscillator.phase = 0;

    double buffer[BUFFER_SIZE];
    for (int i = 0; i < BUFFER_SIZE; i++) {
        buffer[i] = 0;
    }

    while (1) {
        generate_sine_wave(buffer, BUFFER_SIZE, oscillator.frequency, oscillator.amplitude);

        for (int i = 0; i < BUFFER_SIZE; i++) {
            printf("%f ", buffer[i]);
        }
        printf("\n");

        fflush(stdout);

        oscillator.index++;
        if (oscillator.index >= BUFFER_SIZE) {
            oscillator.index = 0;
        }

        oscillator.frequency += (rand() % 100 - 50) / 100.0;
        if (oscillator.frequency < 20) {
            oscillator.frequency = 20;
        } else if (oscillator.frequency > 20000) {
            oscillator.frequency = 20000;
        }

        oscillator.amplitude += (rand() % 100 - 50) / 100.0;
        if (oscillator.amplitude < 0) {
            oscillator.amplitude = 0;
        } else if (oscillator.amplitude > 1) {
            oscillator.amplitude = 1;
        }

        oscillator.phase += oscillator.frequency / SAMPLE_RATE;
        if (oscillator.phase >= 2 * PI) {
            oscillator.phase -= 2 * PI;
        }
    }

    return 0;
}