//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define WINDOW_SIZE 1024
#define HOP_SIZE 256

int main(int argc, char* argv[]) {
    int i, j, k;
    float x[WINDOW_SIZE];
    float y[WINDOW_SIZE];
    float window[WINDOW_SIZE];
    float overlap[WINDOW_SIZE/2];
    FILE* inputFile;
    FILE* outputFile;

    // Open input and output files
    inputFile = fopen("input.wav", "rb");
    if(inputFile == NULL) {
        printf("Error: Cannot open input file.\n");
        return 1;
    }

    outputFile = fopen("output.wav", "wb");
    if(outputFile == NULL) {
        printf("Error: Cannot open output file.\n");
        fclose(inputFile);
        return 1;
    }

    // Read header from input file
    fseek(inputFile, 44, SEEK_SET);

    // Initialize window function
    for(i=0; i<WINDOW_SIZE; i++) {
        window[i] = 0.5*(1-cos(2*M_PI*i/WINDOW_SIZE));
    }

    // Process audio data
    while(!feof(inputFile)) {
        // Read window of audio data
        fread(x, sizeof(float), WINDOW_SIZE, inputFile);

        // Apply window function
        for(i=0; i<WINDOW_SIZE; i++) {
            y[i] = x[i]*window[i];
        }

        // Calculate overlap
        for(i=0; i<HOP_SIZE/2; i++) {
            overlap[i] = y[i] + y[WINDOW_SIZE-1-i];
        }

        // Write overlap to output file
        fwrite(overlap, sizeof(float), HOP_SIZE/2, outputFile);

        // Shift window
        for(i=0; i<WINDOW_SIZE-HOP_SIZE; i++) {
            x[i] = x[i+HOP_SIZE];
        }

        // Fill end of window with zero padding
        for(i=WINDOW_SIZE-HOP_SIZE; i<WINDOW_SIZE; i++) {
            x[i] = 0;
        }
    }

    // Close files
    fclose(inputFile);
    fclose(outputFile);

    return 0;
}