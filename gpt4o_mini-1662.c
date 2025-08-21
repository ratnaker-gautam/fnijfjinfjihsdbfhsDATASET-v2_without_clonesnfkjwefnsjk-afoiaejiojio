//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 500

typedef struct {
    double x;
    double y;
} Point;

void generate_random_points(Point* points, int num_points) {
    for (int i = 0; i < num_points; ++i) {
        points[i].x = ((double)rand() / RAND_MAX) * 200 - 100;  // Random values between -100 and +100
        points[i].y = ((double)rand() / RAND_MAX) * 200 - 100;  // Random values between -100 and +100
    }
}

double compute_distance(Point a, Point b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

double compute_area(Point a, Point b, Point c) {
    return fabs((a.x*(b.y - c.y) + b.x*(c.y - a.y) + c.x*(a.y - b.y)) / 2.0);
}

void find_closest_pair(Point* points, int num_points, Point* p1, Point* p2) {
    double min_distance = compute_distance(points[0], points[1]);
    *p1 = points[0];
    *p2 = points[1];

    for (int i = 0; i < num_points; ++i) {
        for (int j = i + 1; j < num_points; ++j) {
            double distance = compute_distance(points[i], points[j]);
            if (distance < min_distance) {
                min_distance = distance;
                *p1 = points[i];
                *p2 = points[j];
            }
        }
    }
}

void calculate_convex_hull(Point* points, int num_points, Point* hull, int* hull_size) {
    int l = 0;
    for (int i = 1; i < num_points; i++) {
        if (points[i].x < points[l].x) {
            l = i;
        }
    }

    int p = l, q;
    do {
        hull[(*hull_size)++] = points[p];
        q = (p + 1) % num_points;
        
        for (int i = 0; i < num_points; i++) {
            if (compute_area(points[p], points[i], points[q]) > 0) {
                q = i;
            }
        }
        p = q;

    } while (p != l);
}

void print_points(Point* points, int num_points) {
    for (int i = 0; i < num_points; i++) {
        printf("Point %d: (%.2f, %.2f)\n", i, points[i].x, points[i].y);
    }
}

void print_hull(Point* hull, int num_points) {
    printf("Convex Hull Points:\n");
    for (int i = 0; i < num_points; i++) {
        printf("Hull Point %d: (%.2f, %.2f)\n", i, hull[i].x, hull[i].y);
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    Point points[MAX_POINTS];
    Point closest_pair[2];
    Point convex_hull[MAX_POINTS];
    int hull_size = 0;

    int num_points = 10; // Change this to increase the number of points

    generate_random_points(points, num_points);
    print_points(points, num_points);

    find_closest_pair(points, num_points, &closest_pair[0], &closest_pair[1]);
    printf("Closest Pair: (%.2f, %.2f) and (%.2f, %.2f)\n",
           closest_pair[0].x, closest_pair[0].y, closest_pair[1].x, closest_pair[1].y);

    calculate_convex_hull(points, num_points, convex_hull, &hull_size);
    print_hull(convex_hull, hull_size);

    return 0;
}