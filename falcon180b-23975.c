//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define SAMPLE_RATE 44100
#define FRAME_SIZE 1024
#define NUM_FRAMES 10

typedef struct {
    int16_t left;
    int16_t right;
} audio_frame_t;

int main() {
    audio_frame_t *audio_buffer;
    audio_buffer = (audio_frame_t *) malloc(NUM_FRAMES * sizeof(audio_frame_t));

    for (int i = 0; i < NUM_FRAMES; i++) {
        audio_buffer[i].left = rand() % 32768 - 16384;
        audio_buffer[i].right = rand() % 32768 - 16384;
    }

    int16_t *left_channel = (int16_t *) malloc(SAMPLE_RATE * sizeof(int16_t));
    int16_t *right_channel = (int16_t *) malloc(SAMPLE_RATE * sizeof(int16_t));

    for (int i = 0; i < SAMPLE_RATE; i++) {
        left_channel[i] = 0;
        right_channel[i] = 0;
    }

    for (int i = 0; i < NUM_FRAMES; i++) {
        for (int j = 0; j < FRAME_SIZE; j++) {
            left_channel[i * FRAME_SIZE + j] += audio_buffer[i].left;
            right_channel[i * FRAME_SIZE + j] += audio_buffer[i].right;
        }
    }

    free(audio_buffer);

    int16_t *output_buffer = (int16_t *) malloc(SAMPLE_RATE * sizeof(int16_t));

    for (int i = 0; i < SAMPLE_RATE; i++) {
        output_buffer[i] = (left_channel[i] + right_channel[i]) / 2;
    }

    FILE *output_file = fopen("output.raw", "wb");
    fwrite(output_buffer, sizeof(int16_t), SAMPLE_RATE, output_file);
    fclose(output_file);

    free(left_channel);
    free(right_channel);
    free(output_buffer);

    return 0;
}