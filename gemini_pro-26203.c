//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Shannon entropy
double entropy(int *data, int N) {
    double H = 0;
    for (int i = 0; i < N; i++) {
        if (data[i] != 0) {
            H -= data[i] * log2(data[i]);
        }
    }
    return H;
}

// Mutual information
double mutual_information(int *data1, int *data2, int N) {
    double H1 = entropy(data1, N);
    double H2 = entropy(data2, N);
    double H12 = entropy(data1, N) + entropy(data2, N);
    return H1 + H2 - H12;
}

// Conditional entropy
double conditional_entropy(int *data1, int *data2, int N) {
    double H12 = entropy(data1, N) + entropy(data2, N);
    return H12 - mutual_information(data1, data2, N);
}

// Information gain
double information_gain(int *data1, int *data2, int N) {
    return entropy(data1, N) - conditional_entropy(data1, data2, N);
}

int main() {
    // Data
    int data1[] = {1, 2, 3, 4, 5};
    int data2[] = {6, 7, 8, 9, 10};
    int N = 5;

    // Shannon entropy
    printf("Shannon entropy of data1: %f\n", entropy(data1, N));
    printf("Shannon entropy of data2: %f\n", entropy(data2, N));

    // Mutual information
    printf("Mutual information between data1 and data2: %f\n", mutual_information(data1, data2, N));

    // Conditional entropy
    printf("Conditional entropy of data1 given data2: %f\n", conditional_entropy(data1, data2, N));

    // Information gain
    printf("Information gain of data1 from data2: %f\n", information_gain(data1, data2, N));

    return 0;
}