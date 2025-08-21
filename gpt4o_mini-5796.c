//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_SAMPLES 100

// Function to generate random numbers for our dataset
void generate_random_data(int data[], int size, int lower_bound, int upper_bound) {
    for (int i = 0; i < size; i++) {
        data[i] = (rand() % (upper_bound - lower_bound + 1)) + lower_bound;
    }
}

// Function to calculate the mean of the dataset
double calculate_mean(int data[], int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += data[i];
    }
    return (double)sum / size;
}

// Function to calculate the standard deviation of the dataset
double calculate_stddev(int data[], int size, double mean) {
    double sum_squared_diff = 0.0;
    for (int i = 0; i < size; i++) {
        sum_squared_diff += (data[i] - mean) * (data[i] - mean);
    }
    return sqrt(sum_squared_diff / size);
}

// Function to display the data in a formatted manner
void display_data(int data[], int size) {
    printf("Data:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", data[i]);
        if (i % 10 == 9) {
            printf("\n");
        }
    }
    printf("\n");
}

int main() {
    int data[NUM_SAMPLES];
    srand(time(NULL)); // Seed the random number generator

    // Generate random data between 1 and 100
    generate_random_data(data, NUM_SAMPLES, 1, 100);
    
    // Display the generated data
    display_data(data, NUM_SAMPLES);

    // Calculate statistics
    double mean = calculate_mean(data, NUM_SAMPLES);
    double stddev = calculate_stddev(data, NUM_SAMPLES, mean);

    // Display the results
    printf("Mean: %.2f\n", mean);
    printf("Standard Deviation: %.2f\n", stddev);

    // Calculate minimum and maximum values
    int min = data[0], max = data[0];
    for (int i = 1; i < NUM_SAMPLES; i++) {
        if (data[i] < min) {
            min = data[i];
        }
        if (data[i] > max) {
            max = data[i];
        }
    }

    // Display min and max
    printf("Minimum Value: %d\n", min);
    printf("Maximum Value: %d\n", max);

    // Perform some additional calculations: Variance
    double variance = stddev * stddev;
    printf("Variance: %.2f\n", variance);

    // Calculate the median
    // Bubble sort to help find the median
    for (int i = 0; i < NUM_SAMPLES - 1; i++) {
        for (int j = 0; j < NUM_SAMPLES - i - 1; j++) {
            if (data[j] > data[j + 1]) {
                int temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
            }
        }
    }

    double median;
    if (NUM_SAMPLES % 2 == 0) {
        median = (data[NUM_SAMPLES/2 - 1] + data[NUM_SAMPLES/2]) / 2.0;
    } else {
        median = data[NUM_SAMPLES/2];
    }

    // Display the median
    printf("Median: %.2f\n", median);

    // Checking frequencies of data against a threshold
    int threshold = 50;
    int count_above_threshold = 0;
    for (int i = 0; i < NUM_SAMPLES; i++) {
        if (data[i] > threshold) {
            count_above_threshold++;
        }
    }
    
    printf("Count of values above %d: %d\n", threshold, count_above_threshold);

    return 0;
}