//MISTRAL-7B DATASET v1.0 Category: Digital signal processing ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_TAPS 5
#define SAMPLE_RATE 8000
#define BUFFER_SIZE (SAMPLE_RATE / 10)

typedef struct {
    double b[NUM_TAPS];
    double a[NUM_TAPS];
} FilterCoeffs;

void initFilterCoeffs(FilterCoeffs* coeffs, double b0, double b1, double b2, double a1, double a2) {
    coeffs->b[0] = b0;
    coeffs->b[1] = b1;
    coeffs->b[2] = b2;
    coeffs->a[0] = 1.0 - a1 - a2;
    coeffs->a[1] = a1;
    coeffs->a[2] = a2;
}

void filter(double input, FilterCoeffs* coeffs, double* output) {
    double temp = 0;
    for (int i = 0; i < NUM_TAPS; i++) {
        temp += coeffs->b[i] * input;
        input = input - coeffs->a[i] * input + coeffs->b[i] * output[i];
    }
    *output = temp;
}

void processInput(double* inputBuffer, int bufferSize) {
    FilterCoeffs coeffs = {0};
    double outputBuffer[NUM_TAPS] = {0};

    initFilterCoeffs(&coeffs, 1.0, 0.5, 0.25, 0.5, 0.25);

    for (int i = 0; i < bufferSize; i++) {
        filter(inputBuffer[i], &coeffs, outputBuffer);
        printf("Filtered sample: %.4f\n", outputBuffer[0]);
        inputBuffer[i + 1] = outputBuffer[0]; // Feedback the filtered sample back to the input
    }
}

int main() {
    double inputBuffer[BUFFER_SIZE] = {0};

    printf("Press enter to start the program...\n");
    getchar();

    processInput(inputBuffer, BUFFER_SIZE);

    return 0;
}