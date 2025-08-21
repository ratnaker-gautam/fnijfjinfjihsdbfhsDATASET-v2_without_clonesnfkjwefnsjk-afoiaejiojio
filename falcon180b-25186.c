//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define BUFFER_SIZE 1024

typedef struct {
    int index;
    float value;
} DelayLine;

void initDelayLine(DelayLine* dl, float delayMs) {
    dl->index = 0;
    dl->value = 0.0;
    float samples = delayMs * SAMPLE_RATE / 1000.0;
    dl->index = round(samples);
}

void processBuffer(float* buffer, int bufferSize, DelayLine* dl, float feedback) {
    for (int i = 0; i < bufferSize; ++i) {
        float in = buffer[i];
        float out = 0.0;

        if (dl->index > 0) {
            int index = dl->index - 1;
            if (index < 0) {
                index += BUFFER_SIZE;
            }
            out = dl->value;
        }

        out += in;
        out *= feedback;

        buffer[i] = out;

        if (++dl->index >= BUFFER_SIZE) {
            dl->index = 0;
        }

        dl->value = out;
    }
}

int main() {
    DelayLine dl;
    initDelayLine(&dl, 500);

    float buffer[BUFFER_SIZE];
    for (int i = 0; i < BUFFER_SIZE; ++i) {
        buffer[i] = 0.0;
    }

    for (int i = 0; i < 44100 * 5; ++i) {
        float sample = (float)i / SAMPLE_RATE;
        buffer[i % BUFFER_SIZE] = sample;
        processBuffer(buffer, BUFFER_SIZE, &dl, 0.5);
    }

    for (int i = 0; i < BUFFER_SIZE; ++i) {
        printf("%f\n", buffer[i]);
    }

    return 0;
}