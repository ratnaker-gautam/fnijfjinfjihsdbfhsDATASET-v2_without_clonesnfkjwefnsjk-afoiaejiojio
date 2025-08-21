//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: statistical
#include <stdio.h>
#include <stdlib.h>

// Data structure to store a data point
typedef struct data_point {
    int x;
    int y;
} data_point;

// Function to compare two data points by their x-coordinates
int compare_data_points(const void *a, const void *b) {
    const data_point *p1 = (const data_point *)a;
    const data_point *p2 = (const data_point *)b;
    return p1->x - p2->x;
}

// Function to find the maximum number of points that can be selected
// such that no two points have the same x-coordinate
int max_num_points(data_point *points, int n) {
    // Sort the points by their x-coordinates
    qsort(points, n, sizeof(data_point), compare_data_points);

    // Initialize the maximum number of points to 1
    int max_num = 1;

    // Initialize the current x-coordinate to the x-coordinate of the first point
    int current_x = points[0].x;

    // Iterate over the remaining points
    for (int i = 1; i < n; i++) {
        // If the current point has the same x-coordinate as the previous point,
        // then skip it
        if (points[i].x == current_x) {
            continue;
        }

        // Otherwise, update the current x-coordinate and increment the maximum number of points
        current_x = points[i].x;
        max_num++;
    }

    // Return the maximum number of points
    return max_num;
}

// Main function
int main() {
    // Initialize the data points
    data_point points[] = {
        {1, 2},
        {3, 4},
        {5, 6},
        {7, 8},
        {9, 10},
        {11, 12},
        {13, 14},
        {15, 16},
        {17, 18},
        {19, 20}
    };

    // Find the maximum number of points that can be selected
    int max_num = max_num_points(points, 10);

    // Print the maximum number of points
    printf("The maximum number of points that can be selected is: %d\n", max_num);

    return 0;
}