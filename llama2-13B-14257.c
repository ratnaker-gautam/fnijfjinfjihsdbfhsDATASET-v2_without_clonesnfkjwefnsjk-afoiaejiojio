//LLAMA2-13B DATASET v1.0 Category: Database querying ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define SAMPLE_SIZE 1000
#define MIN_VALUE -100
#define MAX_VALUE 100

// Define a struct to hold the data
struct data {
    int age;
    char gender;
    double income;
};

// Function to generate random data
void generate_data(struct data *data, int num_samples) {
    srand(time(NULL));
    for (int i = 0; i < num_samples; i++) {
        data[i].age = rand() % 100 + 1;
        data[i].gender = 'M' + (rand() % 2);
        data[i].income = rand() % (MAX_VALUE - MIN_VALUE) + MIN_VALUE;
    }
}

// Function to calculate the mean and standard deviation
void calculate_stats(struct data data[], int num_samples) {
    int i;
    double mean = 0, sum = 0;
    for (i = 0; i < num_samples; i++) {
        sum += data[i].income;
    }
    mean = sum / num_samples;

    double variance = 0, sum_squared = 0;
    for (i = 0; i < num_samples; i++) {
        double diff = data[i].income - mean;
        variance += diff * diff;
        sum_squared += diff * diff;
    }
    variance = variance / num_samples;
    variance = sqrt(variance);

    printf("Mean income: %f\n", mean);
    printf("Standard deviation: %f\n", variance);
}

int main() {
    // Generate some random data
    struct data data[SAMPLE_SIZE];
    generate_data(data, SAMPLE_SIZE);

    // Calculate the mean and standard deviation
    calculate_stats(data, SAMPLE_SIZE);

    return 0;
}