//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// A structure to represent a point in 2D space
typedef struct point {
    int x;
    int y;
} point;

// A function to compare two points by their x-coordinates
int compare_x(const void *a, const void *b) {
    const point *p1 = (const point *)a;
    const point *p2 = (const point *)b;
    return p1->x - p2->x;
}

// A function to compare two points by their y-coordinates
int compare_y(const void *a, const void *b) {
    const point *p1 = (const point *)a;
    const point *p2 = (const point *)b;
    return p1->y - p2->y;
}

// A function to find the minimum distance between two points
double min_distance(const point *p1, const point *p2) {
    return sqrt(pow(p2->x - p1->x, 2) + pow(p2->y - p1->y, 2));
}

// A function to find the minimum distance between a point and a set of points
double min_distance_to_set(const point *p, const point *points, int n) {
    double min_dist = min_distance(p, &points[0]);
    for (int i = 1; i < n; i++) {
        double dist = min_distance(p, &points[i]);
        if (dist < min_dist) {
            min_dist = dist;
        }
    }
    return min_dist;
}

// A function to find the minimum distance between two sets of points
double min_distance_between_sets(const point *points1, int n1, const point *points2, int n2) {
    double min_dist = min_distance(&points1[0], &points2[0]);
    for (int i = 0; i < n1; i++) {
        for (int j = 0; j < n2; j++) {
            double dist = min_distance(&points1[i], &points2[j]);
            if (dist < min_dist) {
                min_dist = dist;
            }
        }
    }
    return min_dist;
}

// A function to find the closest pair of points in a set of points
double closest_pair(const point *points, int n) {
    // Sort the points by their x-coordinates
    qsort(points, n, sizeof(point), compare_x);

    // Initialize the minimum distance to the distance between the first two points
    double min_dist = min_distance(&points[0], &points[1]);

    // Iterate over the points, keeping track of the closest pair of points so far
    for (int i = 0; i < n; i++) {
        // Find the minimum distance between the current point and the points that have been seen so far
        double dist = min_distance_to_set(&points[i], points, i);
        if (dist < min_dist) {
            min_dist = dist;
        }
    }

    return min_dist;
}

// A function to find the closest pair of points in two sets of points
double closest_pair_between_sets(const point *points1, int n1, const point *points2, int n2) {
    // Sort the points by their x-coordinates
    qsort(points1, n1, sizeof(point), compare_x);
    qsort(points2, n2, sizeof(point), compare_x);

    // Initialize the minimum distance to the distance between the first two points
    double min_dist = min_distance(&points1[0], &points2[0]);

    // Iterate over the points in the first set, keeping track of the closest pair of points so far
    for (int i = 0; i < n1; i++) {
        // Find the minimum distance between the current point and the points in the second set that have been seen so far
        double dist = min_distance_to_set(&points1[i], points2, i);
        if (dist < min_dist) {
            min_dist = dist;
        }
    }

    // Iterate over the points in the second set, keeping track of the closest pair of points so far
    for (int i = 0; i < n2; i++) {
        // Find the minimum distance between the current point and the points in the first set that have been seen so far
        double dist = min_distance_to_set(&points2[i], points1, i);
        if (dist < min_dist) {
            min_dist = dist;
        }
    }

    return min_dist;
}

int main() {
    // Create a set of points
    point points[] = {{1, 2}, {3, 4}, {5, 6}, {7, 8}};
    int n = sizeof(points) / sizeof(points[0]);

    // Find the closest pair of points in the set
    double min_dist = closest_pair(points, n);
    printf("The minimum distance between a pair of points in the set is: %f\n", min_dist);

    // Create another set of points
    point points2[] = {{1, 2}, {3, 4}, {5, 6}, {7, 8}, {9, 10}};
    int n2 = sizeof(points2) / sizeof(points2[0]);

    // Find the closest pair of points between the two sets
    min_dist = closest_pair_between_sets(points, n, points2, n2);
    printf("The minimum distance between a pair of points between the two sets is: %f\n", min_dist);

    return 0;
}