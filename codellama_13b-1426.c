//Code Llama-13B DATASET v1.0 Category: Performance-Critical Component ; Style: irregular
// Performance-Critical Component Example Program
// In an irregular style

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VAL 1000000
#define MIN_VAL 10

// Custom data type for storing values
typedef struct {
    int x;
    int y;
} point_t;

// Function to generate a random point
point_t generate_point() {
    point_t p;
    p.x = (rand() % (MAX_VAL - MIN_VAL + 1)) + MIN_VAL;
    p.y = (rand() % (MAX_VAL - MIN_VAL + 1)) + MIN_VAL;
    return p;
}

// Function to calculate the distance between two points
int distance(point_t p1, point_t p2) {
    return (int)sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
}

// Function to sort points based on distance from origin
void sort_points(point_t points[], int n) {
    point_t temp;
    int i, j;

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (distance(points[i], points[j]) > distance(points[j], points[i])) {
                temp = points[i];
                points[i] = points[j];
                points[j] = temp;
            }
        }
    }
}

// Function to print the sorted points
void print_points(point_t points[], int n) {
    int i;

    for (i = 0; i < n; i++) {
        printf("%d %d\n", points[i].x, points[i].y);
    }
}

int main() {
    srand(time(NULL));

    // Generate 10000 random points
    point_t points[10000];
    int i;
    for (i = 0; i < 10000; i++) {
        points[i] = generate_point();
    }

    // Sort the points based on distance from origin
    sort_points(points, 10000);

    // Print the sorted points
    print_points(points, 10000);

    return 0;
}