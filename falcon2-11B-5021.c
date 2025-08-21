//Falcon2-11B DATASET v1.0 Category: Digital signal processing ; Style: calm
#include <stdio.h>
#include <math.h>

void fft(float* input, int n, float* output) {
    // Copy the input signal to the output array
    for (int i = 0; i < n; i++) {
        output[i] = input[i];
    }

    // Apply the Cooley-Tukey algorithm
    for (int k = 0; k < n / 2; k++) {
        // Split the input array into two halves
        float* mid = &input[k];
        float* first = &input[0];
        float* second = &input[k + 1];

        // Compute the FFT of the two halves
        fft(first, n / 2, first);
        fft(second, n / 2, second);

        // Apply the Inverse FFT to the two halves
        for (int i = 0; i < n / 2; i++) {
            float temp = first[i] + second[i];
            first[i] = mid[i];
            second[i] = temp;
        }

        // Swap the two halves
        first = &input[0];
        second = &input[k + 1];
        mid = &input[k];
    }
}

int main() {
    // Define the input signal
    float input[] = {1.0, 2.0, 3.0, 4.0, 5.0};
    int n = sizeof(input) / sizeof(input[0]);

    // Compute the FFT of the input signal
    float output[n];
    fft(input, n, output);

    // Print the output signal
    printf("FFT of input signal:\n");
    for (int i = 0; i < n; i++) {
        printf("%.2f ", output[i]);
    }
    printf("\n");

    return 0;
}