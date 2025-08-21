//Gemma-7B DATASET v1.0 Category: Audio processing ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define BUFFER_SIZE 2048

typedef struct Sample
{
    short int samples[BUFFER_SIZE];
    int currentSampleIndex;
    int sampleRate;
} Sample;

Sample sample;

void initializeSample()
{
    sample.currentSampleIndex = 0;
    sample.sampleRate = SAMPLE_RATE;
    sample.samples[0] = 128;
    for (int i = 1; i < BUFFER_SIZE; i++)
    {
        sample.samples[i] = 0;
    }
}

void addToSample(int value)
{
    sample.samples[sample.currentSampleIndex] = value;
    sample.currentSampleIndex++;

    if (sample.currentSampleIndex >= BUFFER_SIZE - 1)
    {
        sample.currentSampleIndex = 0;
    }
}

void playSample()
{
    for (int i = 0; i < BUFFER_SIZE; i++)
    {
        int sampleValue = sample.samples[i];
        printf("%d ", sampleValue);
    }

    printf("\n");
}

int main()
{
    initializeSample();

    addToSample(200);
    addToSample(150);
    addToSample(220);
    addToSample(120);

    playSample();

    return 0;
}