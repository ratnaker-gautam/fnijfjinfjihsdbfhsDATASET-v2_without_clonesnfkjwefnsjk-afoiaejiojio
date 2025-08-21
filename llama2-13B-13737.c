//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_DATAPOINTS 1000
#define MIN_VALUE -10.0
#define MAX_VALUE 10.0

// Structure to store a single data point
typedef struct {
    double x;
    double y;
} data_point_t;

// Function to generate random data points
void generate_data(data_point_t *data, int num_points) {
    int i;
    for (i = 0; i < num_points; i++) {
        data[i].x = (double)rand() / RAND_MAX * (MAX_VALUE - MIN_VALUE) + MIN_VALUE;
        data[i].y = (double)rand() / RAND_MAX * (MAX_VALUE - MIN_VALUE) + MIN_VALUE;
    }
}

// Function to calculate the mean and standard deviation of the data
void calculate_stats(data_point_t *data, int num_points) {
    double sum_x = 0;
    double sum_y = 0;
    double sum_squared_x = 0;
    double sum_squared_y = 0;
    int i;

    for (i = 0; i < num_points; i++) {
        sum_x += data[i].x;
        sum_y += data[i].y;
        sum_squared_x += data[i].x * data[i].x;
        sum_squared_y += data[i].y * data[i].y;
    }

    double mean_x = sum_x / num_points;
    double mean_y = sum_y / num_points;
    double std_dev_x = sqrt(sum_squared_x / (num_points - 1));
    double std_dev_y = sqrt(sum_squared_y / (num_points - 1));

    printf("Mean X: %.2f\n", mean_x);
    printf("Mean Y: %.2f\n", mean_y);
    printf("Std Dev X: %.2f\n", std_dev_x);
    printf("Std Dev Y: %.2f\n", std_dev_y);
}

int main() {
    data_point_t data[MAX_DATAPOINTS];
    int num_points = 50;

    // Generate random data points
    generate_data(data, num_points);

    // Calculate the mean and standard deviation of the data
    calculate_stats(data, num_points);

    return 0;
}