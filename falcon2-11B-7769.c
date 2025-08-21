//Falcon2-11B DATASET v1.0 Category: Audio processing ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

#define MAX_SIZE 10000000
#define THRESHOLD 0.5

void analyze_audio(const char* filename, int threshold) {
    FILE *fp;
    fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return;
    }

    int data[MAX_SIZE];
    int count = fread(data, sizeof(int), MAX_SIZE, fp);
    fclose(fp);

    if (count!= MAX_SIZE) {
        printf("Error reading file.\n");
        return;
    }

    int size = count / 2;
    int *arr = (int *)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        arr[i] = data[i];
    }

    float *spec = (float *)malloc(size * sizeof(float));
    for (int i = 0; i < size; i++) {
        spec[i] = 0.0f;
    }

    for (int i = 0; i < size; i++) {
        spec[i] += arr[i] * arr[i];
    }

    for (int i = 0; i < size; i++) {
        spec[i] = sqrtf(spec[i]);
    }

    for (int i = 0; i < size; i++) {
        if (spec[i] > threshold) {
            printf("%d: %.2f\n", i, spec[i]);
        }
    }

    free(spec);
    free(arr);
}

int main() {
    const char* filename = "audio.wav";
    int threshold = THRESHOLD;

    analyze_audio(filename, threshold);

    return 0;
}