//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 1000

typedef struct {
    double x;
    double y;
} Point;

double calculate_distance(Point a, Point b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

double calculate_perimeter(Point points[], int num_points) {
    double perimeter = 0.0;
    for (int i = 0; i < num_points; i++) {
        perimeter += calculate_distance(points[i], points[(i + 1) % num_points]);
    }
    return perimeter;
}

Point generate_random_point(double range) {
    Point p;
    p.x = ((double)rand() / RAND_MAX) * range;
    p.y = ((double)rand() / RAND_MAX) * range;
    return p;
}

void generate_random_polygon(Point points[], int *num_points, double range) {
    *num_points = rand() % MAX_POINTS + 3; // at least 3 points
    for (int i = 0; i < *num_points; i++) {
        points[i] = generate_random_point(range);
    }
}

void print_points(Point points[], int num_points) {
    for (int i = 0; i < num_points; i++) {
        printf("Point %d: (%.2f, %.2f)\n", i + 1, points[i].x, points[i].y);
    }
}

void sort_points(Point points[], int num_points) {
    for (int i = 0; i < num_points - 1; i++) {
        for (int j = 0; j < num_points - i - 1; j++) {
            if (points[j].x > points[j + 1].x) {
                Point temp = points[j];
                points[j] = points[j + 1];
                points[j + 1] = temp;
            }
        }
    }
}

double calculate_area(Point points[], int num_points) {
    double area = 0.0;
    for (int i = 0; i < num_points; i++) {
        area += (points[i].x * points[(i + 1) % num_points].y) - 
                (points[(i + 1) % num_points].x * points[i].y);
    }
    return fabs(area) / 2.0;
}

int main() {
    srand(time(NULL));
    Point points[MAX_POINTS];
    int num_points;
    double range = 100.0;

    generate_random_polygon(points, &num_points, range);
    printf("Random Polygon Points:\n");
    print_points(points, num_points);

    printf("\nSorting Points by X Coordinate...\n");
    sort_points(points, num_points);
    printf("Sorted Points:\n");
    print_points(points, num_points);

    double perimeter = calculate_perimeter(points, num_points);
    printf("\nCalculated Perimeter: %.2f\n", perimeter);

    double area = calculate_area(points, num_points);
    printf("Calculated Area: %.2f\n", area);

    return 0;
}