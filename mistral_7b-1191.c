//MISTRAL-7B DATASET v1.0 Category: Digital signal processing ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 8000
#define NUM_SAMPLES 1024
#define MAX_WINDOW_SIZE 25

typedef struct {
    float data[NUM_SAMPLES];
    int len;
} Signal;

void read_data(Signal *signal, const char *filename);
void write_data(const Signal *signal, const char *filename);
float moving_average(const Signal *input, float *output, int window_size, int start_index);

int main() {
    Signal input, output;
    int window_size;
    char input_filename[] = "input.wav";
    char output_filename[] = "output.wav";

    read_data(&input, input_filename);

    printf("Enter window size: ");
    scanf("%d", &window_size);

    if (window_size > MAX_WINDOW_SIZE) {
        printf("Error: Window size exceeds maximum limit.\n");
        return 1;
    }

    moving_average(&input, &output.data, window_size, 0);
    output.len = NUM_SAMPLES;

    write_data(&output, output_filename);

    printf("Moving average filter applied with window size %d.\n", window_size);

    return 0;
}

void read_data(Signal *signal, const char *filename) {
    FILE *file;
    short int sample;
    int i;

    file = fopen(filename, "rb");

    if (file == NULL) {
        perror("Error opening file.");
        exit(EXIT_FAILURE);
    }

    for (i = 0; i < NUM_SAMPLES; i++) {
        fread(&sample, sizeof(short int), 1, file);
        signal->data[i] = sample / 32768.0f;
    }

    fclose(file);
    signal->len = NUM_SAMPLES;
}

void write_data(const Signal *signal, const char *filename) {
    FILE *file;
    short int sample;

    file = fopen(filename, "wb");

    if (file == NULL) {
        perror("Error opening file.");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < signal->len * 2; i += 2) {
        sample = roundf(signal->data[i / 2] * 32768.0f);
        fwrite(&sample, sizeof(short int), 1, file);
        fwrite(&sample, sizeof(short int), 1, file);
    }

    fclose(file);
}

float moving_average(const Signal *input, float *output, int window_size, int start_index) {
    float sum = 0.0f;
    int i;

    for (i = start_index; i < start_index + window_size; i++) {
        sum += input->data[i];
    }

    for (i = start_index; i < NUM_SAMPLES; i++) {
        output[i - start_index] = sum / window_size;
        if (i < start_index + window_size)
            continue;

        sum -= input->data[i - window_size];
        sum += input->data[i];
    }

    return 0.0f;
}