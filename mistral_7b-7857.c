//MISTRAL-7B DATASET v1.0 Category: Compression algorithms ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define SIZE 10000
#define SEED 12345

typedef struct {
    unsigned char data[SIZE];
    float frequency[SIZE];
} Sample;

void generate_samples(Sample* samples);
float calculate_frequency(int index);
void compress_data(Sample* samples, unsigned char* compressed_data);
void decompress_data(unsigned char* compressed_data, Sample* samples);

int main(void) {
    Sample samples;
    unsigned char compressed_data[SIZE];

    srand(SEED);
    generate_samples(&samples);

    compress_data(&samples, compressed_data);

    printf("Original data:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%X ", samples.data[i]);
    }

    printf("\n\nCompressed data:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%X ", compressed_data[i]);
    }

    printf("\n\nDecompressed data:\n");
    Sample decompressed_samples;
    decompress_data(compressed_data, &decompressed_samples);

    for (int i = 0; i < SIZE; i++) {
        printf("%X ", decompressed_samples.data[i]);
    }

    return 0;
}

void generate_samples(Sample* samples) {
    for (int i = 0; i < SIZE; i++) {
        samples->data[i] = (unsigned char) rand() % 256;
    }

    for (int i = 0; i < SIZE; i++) {
        samples->frequency[i] = calculate_frequency(i);
    }
}

float calculate_frequency(int index) {
    float x = (sin(M_PI * index / SIZE) + cos(M_PI * sqrt(2) * index / SIZE)) / 2;
    float y = rand() / (float) RAND_MAX;
    return x + y * 0.1;
}

void compress_data(Sample* samples, unsigned char* compressed_data) {
    for (int i = 0; i < SIZE; i++) {
        int index = floor(samples->frequency[i] * SIZE);
        compressed_data[i] = samples->data[index];
    }
}

void decompress_data(unsigned char* compressed_data, Sample* samples) {
    for (int i = 0; i < SIZE; i++) {
        int index = i;
        float frequency = calculate_frequency(i);
        index = floor(frequency * SIZE);
        samples->data[i] = compressed_data[index];
    }
}