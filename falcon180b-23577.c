//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define SAMPLE_RATE 44100
#define BLOCK_SIZE 1024
#define NUM_BLOCKS 44100 / BLOCK_SIZE

typedef struct {
    float freq;
    float amp;
    float phase;
} Oscillator;

void process_audio(float* input, float* output, Oscillator* oscillator) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        float sample = 0;
        for (int j = 0; j < NUM_BLOCKS; j++) {
            sample += oscillator[j].amp * sin(oscillator[j].phase);
            oscillator[j].phase += oscillator[j].freq * PI * (float)i / SAMPLE_RATE;
            if (oscillator[j].phase > 2 * PI) {
                oscillator[j].phase -= 2 * PI;
            }
        }
        output[i] = sample;
    }
}

int main() {
    Oscillator oscillator[NUM_BLOCKS];
    for (int i = 0; i < NUM_BLOCKS; i++) {
        oscillator[i].freq = 440;
        oscillator[i].amp = 0.5;
        oscillator[i].phase = 0;
    }

    float input[BLOCK_SIZE];
    for (int i = 0; i < BLOCK_SIZE; i++) {
        input[i] = 0;
    }

    float output[BLOCK_SIZE];
    process_audio(input, output, oscillator);

    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%f\n", output[i]);
    }

    return 0;
}