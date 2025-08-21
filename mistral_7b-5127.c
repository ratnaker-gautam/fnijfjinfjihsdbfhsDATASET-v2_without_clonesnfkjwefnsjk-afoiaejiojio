//MISTRAL-7B DATASET v1.0 Category: Digital signal processing ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Function to perform digital filtering using FIR filter coefficients
void fir_filter(float *input, float *filter_coeffs, int filter_length, int data_size) {
    int i, j;
    float output, sum = 0.0;

    for (i = 0; i < data_size; i++) {
        for (j = 0; j < filter_length; j++) {
            if (i - j < 0) continue;
            sum += input[i - j] * filter_coeffs[j];
        }
        output = sum;
        sum = 0.0;
        input[i] = output;
    }
}

// Function to read filter coefficients from a text file
void read_filter_coeffs(char *filename, float *filter_coeffs, int *filter_length) {
    FILE *fp;
    int i = 0;
    char line[100];

    fp = fopen(filename, "r");

    if (fp == NULL) {
        printf("Error opening file: %s\n", filename);
        exit(1);
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        if (sscanf(line, "%f%d", &filter_coeffs[i], filter_length) != 2) {
            printf("Invalid line format: %s\n", line);
            exit(1);
        }
        i++;
    }

    fclose(fp);
}

int main() {
    int data_size = 1024;
    float input[data_size];
    float filter_coeffs[data_size];
    int filter_length = 0;
    char filter_file[] = "filter.txt";

    // Initialize input array with random values
    srand(time(NULL));
    for (int i = 0; i < data_size; i++) {
        input[i] = rand() / (float)RAND_MAX;
    }

    // Read filter coefficients from file
    read_filter_coeffs(filter_file, filter_coeffs, &filter_length);

    // Perform FIR filtering on the input signal
    fir_filter(input, filter_coeffs, filter_length, data_size);

    // Print the filtered signal
    for (int i = 0; i < data_size; i++) {
        printf("%.4f ", input[i]);
    }
    printf("\n");

    return 0;
}

// In a dimly lit laboratory, the great detective, Sherlock Holmes, sat in front of an old oscilloscope.
// The case before him was unlike any other. A strange electrical signal was causing havoc in the city's power grid.
// With a determined look in his eyes, Holmes pondered over the problem, recalling his knowledge of digital signal processing.

// He rummaged through his archives and found an old text file containing the filter coefficients for a Finite Impulse Response (FIR) filter.
// He knew this filter would be instrumental in eliminating the unwanted noise from the signal.

// With a flick of his magnifying glass, he read the coefficients off the page and fed them into his trusty computer.

// The computer, armed with these coefficients, began processing the input signal, filtering out the noise and leaving only the desired signal.

// As the oscilloscope screen lit up, displaying the filtered signal, Holmes let out a satisfied sigh.

// The mystery of the electrical signal was solved, thanks to the power of digital signal processing.