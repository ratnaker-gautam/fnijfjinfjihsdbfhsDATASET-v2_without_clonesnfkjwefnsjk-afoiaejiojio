//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <stdbool.h>

#define MAX_FRAME_SIZE 1024
#define MAX_NUM_CHANNELS 2
#define SAMPLE_RATE 44100
#define FRAME_SIZE (SAMPLE_RATE / 100)
#define NUM_CHANNELS 1

typedef struct {
    int16_t left;
    int16_t right;
} frame_t;

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "rb");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    frame_t *frame = malloc(MAX_FRAME_SIZE * sizeof(frame_t));
    if (frame == NULL) {
        printf("Error allocating memory for frame.\n");
        fclose(input_file);
        return 1;
    }

    bool eof = false;
    while (!eof) {
        int bytes_read = fread(frame, sizeof(frame_t), MAX_FRAME_SIZE, input_file);
        if (bytes_read == 0) {
            eof = true;
        } else if (bytes_read < 0) {
            printf("Error reading input file.\n");
            fclose(input_file);
            free(frame);
            return 1;
        }

        for (int i = 0; i < bytes_read / sizeof(frame_t); i++) {
            int16_t left = frame[i].left;
            int16_t right = frame[i].right;

            int16_t sum = left + right;
            int16_t difference = left - right;

            int16_t mid = (sum + difference) / 2;
            int16_t side = left - mid;

            frame[i].left = mid;
            frame[i].right = side;
        }

        if (bytes_read % sizeof(frame_t)!= 0) {
            printf("Warning: Frames are not aligned to %d bytes.\n", sizeof(frame_t));
        }
    }

    fclose(input_file);
    free(frame);

    return 0;
}