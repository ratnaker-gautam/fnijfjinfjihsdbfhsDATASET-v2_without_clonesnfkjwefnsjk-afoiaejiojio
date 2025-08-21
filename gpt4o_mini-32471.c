//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_ELEMENTS 1000

// Function prototypes
double calculate_mean(int data[], int n);
double calculate_median(int data[], int n);
double calculate_standard_deviation(int data[], int n, double mean);
int calculate_mode(int data[], int n);
void print_statistics(int data[], int n);

int main() {
    srand(time(NULL)); // Seed the random number generator
    int data[NUM_ELEMENTS];

    // Generate random data
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        data[i] = rand() % 100; // Random numbers between 0 and 99
    }

    // Print the generated data
    printf("Generated Data:\n");
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        printf("%d ", data[i]);
    }
    printf("\n\n");

    // Print statistics
    print_statistics(data, NUM_ELEMENTS);

    return 0;
}

// Function to calculate the mean
double calculate_mean(int data[], int n) {
    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        sum += data[i];
    }
    return sum / n;
}

// Function to calculate the median
double calculate_median(int data[], int n) {
    // Sort the array for median calculation
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (data[j] > data[j + 1]) {
                int temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
            }
        }
    }
    if (n % 2 == 0) {
        return (data[n / 2 - 1] + data[n / 2]) / 2.0;
    } else {
        return data[n / 2];
    }
}

// Function to calculate the standard deviation
double calculate_standard_deviation(int data[], int n, double mean) {
    double sum_squared_diff = 0.0;
    for (int i = 0; i < n; i++) {
        sum_squared_diff += (data[i] - mean) * (data[i] - mean);
    }
    return sqrt(sum_squared_diff / n);
}

// Function to calculate the mode
int calculate_mode(int data[], int n) {
    int max_value = 0, max_count = 0;

    for (int i = 0; i < n; ++i) {
        int count = 0;
        for (int j = 0; j < n; ++j) {
            if (data[j] == data[i])
                count++;
        }
        if (count > max_count) {
            max_count = count;
            max_value = data[i];
        }
    }
    return max_value;
}

// Function to print statistics
void print_statistics(int data[], int n) {
    clock_t start, end;

    // Calculate mean
    start = clock();
    double mean = calculate_mean(data, n);
    end = clock();
    printf("Mean: %f, Time taken: %lf seconds\n", mean, (double)(end - start) / CLOCKS_PER_SEC);

    // Calculate median
    start = clock();
    double median = calculate_median(data, n);
    end = clock();
    printf("Median: %f, Time taken: %lf seconds\n", median, (double)(end - start) / CLOCKS_PER_SEC);

    // Calculate standard deviation
    start = clock();
    double stddev = calculate_standard_deviation(data, n, mean);
    end = clock();
    printf("Standard Deviation: %f, Time taken: %lf seconds\n", stddev, (double)(end - start) / CLOCKS_PER_SEC);

    // Calculate mode
    start = clock();
    int mode = calculate_mode(data, n);
    end = clock();
    printf("Mode: %d, Time taken: %lf seconds\n", mode, (double)(end - start) / CLOCKS_PER_SEC);
}