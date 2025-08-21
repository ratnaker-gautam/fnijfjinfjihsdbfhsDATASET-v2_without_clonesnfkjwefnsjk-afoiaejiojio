//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point points[MAX_POINTS];
    int count;
} PointSet;

void add_point(PointSet* set, double x, double y) {
    if (set->count < MAX_POINTS) {
        set->points[set->count].x = x;
        set->points[set->count].y = y;
        set->count++;
    } else {
        printf("PointSet is full!\n");
    }
}

double calculate_distance(Point a, Point b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

Point find_closest_point(PointSet* set, Point target) {
    Point closest_point = set->points[0];
    double min_distance = calculate_distance(set->points[0], target);
    
    for (int i = 1; i < set->count; i++) {
        double distance = calculate_distance(set->points[i], target);
        if (distance < min_distance) {
            min_distance = distance;
            closest_point = set->points[i];
        }
    }
    
    return closest_point;
}

double calculate_area(Point a, Point b, Point c) {
    return fabs((a.x * (b.y - c.y) + b.x * (c.y - a.y) + c.x * (a.y - b.y)) / 2.0);
}

int is_point_inside_triangle(Point a, Point b, Point c, Point p) {
    double area_abc = calculate_area(a, b, c);
    double area_abp = calculate_area(a, b, p);
    double area_acp = calculate_area(a, c, p);
    double area_bcp = calculate_area(b, c, p);
    
    return fabs(area_abc - (area_abp + area_acp + area_bcp)) < 1e-9;
}

void display_points(PointSet* set) {
    printf("Points in the set:\n");
    for (int i = 0; i < set->count; i++) {
        printf("Point %d: (%.2f, %.2f)\n", i, set->points[i].x, set->points[i].y);
    }
}

void find_triangles(PointSet* set) {
    printf("Finding triangles from the point set:\n");
    for (int i = 0; i < set->count; i++) {
        for (int j = i + 1; j < set->count; j++) {
            for (int k = j + 1; k < set->count; k++) {
                double area = calculate_area(set->points[i], set->points[j], set->points[k]);
                if (area > 0) { // Ensure points are not collinear
                    printf("Triangle: Point A(%.2f, %.2f) Point B(%.2f, %.2f) Point C(%.2f, %.2f) Area: %.2f\n",
                           set->points[i].x, set->points[i].y,
                           set->points[j].x, set->points[j].y,
                           set->points[k].x, set->points[k].y, area);
                }
            }
        }
    }
}

void example_usage() {
    PointSet set = { .count = 0 };
    
    // Adding points to the set
    add_point(&set, 0.0, 0.0);
    add_point(&set, 5.0, 0.0);
    add_point(&set, 0.0, 5.0);
    add_point(&set, 3.0, 1.0);
    add_point(&set, 1.0, 1.0);

    // Display all points
    display_points(&set);

    // Find the closest point to a target point
    Point target = { 1.0, 0.5 };
    Point closest = find_closest_point(&set, target);
    printf("Closest point to (%.2f, %.2f) is (%.2f, %.2f)\n",
           target.x, target.y, closest.x, closest.y);

    // Find triangles and their areas
    find_triangles(&set);
}

int main() {
    example_usage();
    return 0;
}