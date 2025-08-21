//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define WINDOW_SIZE 1024
#define HOP_SIZE 512
#define NUM_SAMPLES 1000

typedef struct {
    float *data;
    int size;
} Signal;

Signal *load_signal(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    Signal *signal = malloc(sizeof(Signal));
    signal->size = 0;

    int16_t buffer[WINDOW_SIZE];
    while (fread(buffer, sizeof(int16_t), WINDOW_SIZE, fp) == WINDOW_SIZE) {
        int16_t *p = buffer;
        for (int i = 0; i < WINDOW_SIZE; i++) {
            signal->data[signal->size++] = (float) *p++ / 32768.0;
        }
    }

    signal->data = realloc(signal->data, signal->size * sizeof(float));
    fclose(fp);

    return signal;
}

void process_signal(Signal *signal, float *output) {
    int16_t *buffer = malloc(WINDOW_SIZE * sizeof(int16_t));
    for (int i = 0; i < signal->size; i++) {
        buffer[i] = signal->data[i] * 32768.0;
    }

    for (int i = 0; i < NUM_SAMPLES; i++) {
        int16_t *in = buffer + i * HOP_SIZE;
        int16_t *out = buffer;
        for (int j = 0; j < WINDOW_SIZE; j++) {
            output[i * WINDOW_SIZE + j] = (float) in[j] / 32768.0;
            out[j] = in[j];
        }
        memcpy(in, out, WINDOW_SIZE * sizeof(int16_t));
    }

    free(buffer);
}

int main() {
    Signal *signal = load_signal("input.wav");
    float *output = malloc(NUM_SAMPLES * WINDOW_SIZE * sizeof(float));

    process_signal(signal, output);

    FILE *fp = fopen("output.wav", "wb");
    if (!fp) {
        printf("Error: could not open file output.wav\n");
        exit(1);
    }

    fwrite(output, sizeof(float), NUM_SAMPLES * WINDOW_SIZE, fp);
    fclose(fp);

    free(signal->data);
    free(signal);
    free(output);

    return 0;
}