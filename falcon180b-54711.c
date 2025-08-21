//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DATA_POINTS 100000

struct data_point {
    int x;
    int y;
};

struct data_point generate_random_data_point() {
    struct data_point point;
    point.x = rand() % 1000;
    point.y = rand() % 1000;
    return point;
}

void generate_random_data(struct data_point *data, int num_points) {
    for (int i = 0; i < num_points; ++i) {
        data[i] = generate_random_data_point();
    }
}

double calculate_mean(struct data_point *data, int num_points) {
    int sum_x = 0;
    int sum_y = 0;

    for (int i = 0; i < num_points; ++i) {
        sum_x += data[i].x;
        sum_y += data[i].y;
    }

    return (double)sum_x / num_points;
}

double calculate_variance(struct data_point *data, int num_points, double mean_x) {
    double sum_squares = 0.0;

    for (int i = 0; i < num_points; ++i) {
        double diff = data[i].x - mean_x;
        sum_squares += diff * diff;
    }

    return sum_squares / num_points;
}

int main() {
    srand(time(NULL));

    struct data_point data[MAX_DATA_POINTS];
    int num_points = 0;

    while (num_points < MAX_DATA_POINTS) {
        generate_random_data(data, num_points);
        ++num_points;
    }

    double mean_x = calculate_mean(data, num_points);
    double variance_x = calculate_variance(data, num_points, mean_x);

    printf("Mean: %.2f\n", mean_x);
    printf("Variance: %.2f\n", variance_x);

    return 0;
}