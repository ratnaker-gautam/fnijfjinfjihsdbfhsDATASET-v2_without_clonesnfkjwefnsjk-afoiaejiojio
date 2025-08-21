//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define BUFFER_SIZE 2048
#define NUM_CHANNELS 2

typedef struct {
    double left;
    double right;
} audio_sample;

void process_audio(audio_sample* buffer, int buffer_size) {
    for (int i = 0; i < buffer_size; i++) {
        buffer[i].left = sin(i * 440 / SAMPLE_RATE);
        buffer[i].right = sin(i * 880 / SAMPLE_RATE);
    }
}

int main() {
    audio_sample* buffer = malloc(sizeof(audio_sample) * BUFFER_SIZE);
    if (!buffer) {
        printf("Error allocating memory\n");
        return 1;
    }

    process_audio(buffer, BUFFER_SIZE);

    FILE* output_file = fopen("output.wav", "wb");
    if (!output_file) {
        printf("Error opening output file\n");
        free(buffer);
        return 1;
    }

    fwrite("RIFF", 1, 4, output_file);
    fwrite(&(int){36 + BUFFER_SIZE}, 4, 1, output_file);
    fwrite("WAVE", 1, 4, output_file);

    fwrite("fmt ", 1, 4, output_file);
    fwrite(&(int){16}, 4, 1, output_file);
    fwrite(&(short){1}, 2, 1, output_file);
    fwrite(&(short){2}, 2, 1, output_file);
    fwrite(&(int){44100}, 4, 1, output_file);
    fwrite(&(int){44100 * NUM_CHANNELS * 2}, 4, 1, output_file);
    fwrite(&(short){16}, 2, 1, output_file);

    fwrite("data", 1, 4, output_file);
    fwrite(buffer, sizeof(audio_sample), BUFFER_SIZE, output_file);

    fclose(output_file);
    free(buffer);

    return 0;
}