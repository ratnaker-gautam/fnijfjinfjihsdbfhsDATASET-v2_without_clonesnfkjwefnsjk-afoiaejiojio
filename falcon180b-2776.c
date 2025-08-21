//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define TRUE 1
#define FALSE 0
#define MAX_SIZE 1000

// Function prototypes
int read_file(char *filename, double *data, int *size);
int FFT(double *data, int size, double *result);
void print_array(double *array, int size);

int main() {
    double data[MAX_SIZE];
    int size;

    // Read data from file
    if (read_file("input.txt", data, &size) == FALSE) {
        printf("Error reading file.\n");
        exit(1);
    }

    // Perform FFT
    FFT(data, size, data);

    // Print results
    printf("Original signal:\n");
    print_array(data, size);

    printf("\nFrequency domain:\n");
    for (int i = 0; i < size/2; i++) {
        printf("%d %.2f\n", i, cabs(data[i]));
    }

    return 0;
}

int read_file(char *filename, double *data, int *size) {
    FILE *file;
    int count = 0;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return FALSE;
    }

    while (fscanf(file, "%lf", &data[count])!= EOF) {
        count++;
    }

    *size = count;
    fclose(file);

    return TRUE;
}

int FFT(double *data, int size, double *result) {
    // Implement FFT algorithm here
    return TRUE;
}

void print_array(double *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%lf ", array[i]);
    }
    printf("\n");
}