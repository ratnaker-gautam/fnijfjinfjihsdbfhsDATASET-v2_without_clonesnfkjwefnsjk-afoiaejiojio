//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 1000
#define PI 3.14159265

typedef struct {
    double x;
    double y;
} Point;

// Function to generate random points within a specified range
void generate_random_points(Point points[], int num_points, double range) {
    for (int i = 0; i < num_points; i++) {
        points[i].x = ((double)rand() / RAND_MAX) * range;
        points[i].y = ((double)rand() / RAND_MAX) * range;
    }
}

// Function to calculate the distance between two points
double calculate_distance(Point a, Point b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

// Function to find the shortest distance between random points
void find_shortest_distance(Point points[], int num_points) {
    double min_distance = INFINITY;
    Point a, b;

    for (int i = 0; i < num_points; i++) {
        for (int j = i + 1; j < num_points; j++) {
            double distance = calculate_distance(points[i], points[j]);
            if (distance < min_distance) {
                min_distance = distance;
                a = points[i];
                b = points[j];
            }
        }
    }
    
    printf("Shortest Distance: %.3f between Point (%.2f, %.2f) and Point (%.2f, %.2f)\n",
           min_distance, a.x, a.y, b.x, b.y);
}

// Function to calculate the centroid of points
Point calculate_centroid(Point points[], int num_points) {
    Point centroid = {0, 0};
    for (int i = 0; i < num_points; i++) {
        centroid.x += points[i].x;
        centroid.y += points[i].y;
    }
    centroid.x /= num_points;
    centroid.y /= num_points;
    return centroid;
}

// Function to calculate the area of the convex hull using the shoelace formula
double calculate_area(Point points[], int num_points) {
    if (num_points < 3) return 0;

    double area = 0;
    for (int i = 0; i < num_points - 1; i++) {
        area += (points[i].x * points[i + 1].y) - (points[i + 1].x * points[i].y);
    }
    area += (points[num_points - 1].x * points[0].y) - (points[0].x * points[num_points - 1].y);
    return fabs(area) / 2.0;
}

// Function to display the points
void display_points(Point points[], int num_points) {
    printf("Generated Points:\n");
    for (int i = 0; i < num_points; i++) {
        printf("Point %d: (%.2f, %.2f)\n", i + 1, points[i].x, points[i].y);
    }
}

int main() {
    srand(time(0));  // Seed for random number generation

    Point points[MAX_POINTS];
    int num_points;

    printf("Enter the number of random points to generate (max %d): ", MAX_POINTS);
    scanf("%d", &num_points);
    
    if (num_points < 1 || num_points > MAX_POINTS) {
        printf("Invalid number of points. Exiting...\n");
        return -1;
    }

    double range;
    printf("Enter the range for points (0 - range): ");
    scanf("%lf", &range);

    generate_random_points(points, num_points, range);
    display_points(points, num_points);
    
    find_shortest_distance(points, num_points);
    
    Point centroid = calculate_centroid(points, num_points);
    printf("Centroid of the points: (%.2f, %.2f)\n", centroid.x, centroid.y);
    
    double area = calculate_area(points, num_points);
    printf("Area enclosed by the points: %.3f\n", area);

    return 0;
}