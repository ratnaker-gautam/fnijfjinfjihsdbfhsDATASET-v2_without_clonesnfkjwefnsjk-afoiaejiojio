//Falcon2-11B DATASET v1.0 Category: Audio processing ; Style: scientific
#include <stdio.h>
#include <math.h>
#include <SDL2/SDL.h>

void sine(int* sample, int length) {
    int i;
    for(i = 0; i < length; i++) {
        *sample = sin((double)i / (double)length * 2 * M_PI);
        sample++;
    }
}

int main() {
    SDL_AudioSpec desired;
    SDL_AudioSpec obtained;
    int i, j, k, l;

    int sample[44100];
    int sample_length = 44100;

    int frequency = 440;

    for(i = 0; i < sample_length; i++) {
        sample[i] = 0;
    }

    for(j = 0; j < sample_length; j++) {
        for(k = 0; k < sample_length; k++) {
            for(l = 0; l < sample_length; l++) {
                sample[j] += sample[k] * sample[l];
            }
        }
    }

    printf("Sine\n");
    sine(sample, sample_length);
    for(i = 0; i < sample_length; i++) {
        printf("%d ", sample[i]);
    }
    printf("\n");

    printf("Square\n");
    for(i = 0; i < sample_length; i++) {
        if(i % 2 == 0) {
            sample[i] = 0;
        } else {
            sample[i] = 1;
        }
    }
    sine(sample, sample_length);
    for(i = 0; i < sample_length; i++) {
        printf("%d ", sample[i]);
    }
    printf("\n");

    printf("Sawtooth\n");
    for(i = 0; i < sample_length; i++) {
        sample[i] = (i / sample_length) % 2;
    }
    sine(sample, sample_length);
    for(i = 0; i < sample_length; i++) {
        printf("%d ", sample[i]);
    }
    printf("\n");

    printf("Triangle\n");
    for(i = 0; i < sample_length; i++) {
        sample[i] = (i / sample_length) % 3;
    }
    sine(sample, sample_length);
    for(i = 0; i < sample_length; i++) {
        printf("%d ", sample[i]);
    }
    printf("\n");

    return 0;
}