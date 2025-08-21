//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the structure of a point in 2D space
typedef struct Point {
    double x;
    double y;
} Point;

// Define the structure of a line segment in 2D space
typedef struct LineSegment {
    Point p1;
    Point p2;
} LineSegment;

// Define the structure of a polygon in 2D space
typedef struct Polygon {
    int num_vertices;
    Point *vertices;
} Polygon;

// Function to create a new point in 2D space
Point *point_create(double x, double y) {
    Point *p = malloc(sizeof(Point));
    if (p == NULL) {
        return NULL;
    }
    p->x = x;
    p->y = y;
    return p;
}

// Function to create a new line segment in 2D space
LineSegment *line_segment_create(Point *p1, Point *p2) {
    LineSegment *ls = malloc(sizeof(LineSegment));
    if (ls == NULL) {
        return NULL;
    }
    ls->p1 = *p1;
    ls->p2 = *p2;
    return ls;
}

// Function to create a new polygon in 2D space
Polygon *polygon_create(int num_vertices) {
    Polygon *poly = malloc(sizeof(Polygon));
    if (poly == NULL) {
        return NULL;
    }
    poly->num_vertices = num_vertices;
    poly->vertices = malloc(sizeof(Point) * num_vertices);
    if (poly->vertices == NULL) {
        free(poly);
        return NULL;
    }
    return poly;
}

// Function to free the memory allocated for a point
void point_free(Point *p) {
    free(p);
}

// Function to free the memory allocated for a line segment
void line_segment_free(LineSegment *ls) {
    free(ls);
}

// Function to free the memory allocated for a polygon
void polygon_free(Polygon *poly) {
    free(poly->vertices);
    free(poly);
}

// Function to calculate the distance between two points
double point_distance(Point *p1, Point *p2) {
    return sqrt(pow(p2->x - p1->x, 2) + pow(p2->y - p1->y, 2));
}

// Function to calculate the length of a line segment
double line_segment_length(LineSegment *ls) {
    return point_distance(&ls->p1, &ls->p2);
}

// Function to calculate the area of a polygon
double polygon_area(Polygon *poly) {
    double area = 0;
    int i;
    for (i = 0; i < poly->num_vertices; i++) {
        Point *p1 = &poly->vertices[i];
        Point *p2 = &poly->vertices[(i + 1) % poly->num_vertices];
        area += p1->x * p2->y - p1->y * p2->x;
    }
    return fabs(area) / 2;
}

// Function to check if a point is inside a polygon
int point_in_polygon(Point *p, Polygon *poly) {
    int i, j;
    int crossings = 0;
    for (i = 0; i < poly->num_vertices; i++) {
        Point *p1 = &poly->vertices[i];
        Point *p2 = &poly->vertices[(i + 1) % poly->num_vertices];
        if (p1->y <= p->y && p2->y > p->y) {
            double x = (p->y - p1->y) * (p2->x - p1->x) / (p2->y - p1->y) + p1->x;
            if (x > p->x) {
                crossings++;
            }
        } else if (p2->y <= p->y && p1->y > p->y) {
            double x = (p->y - p2->y) * (p1->x - p2->x) / (p1->y - p2->y) + p2->x;
            if (x > p->x) {
                crossings++;
            }
        }
    }
    return crossings % 2 == 1;
}

// Function to test the geometric algorithms
int main() {
    // Create a new point
    Point *p1 = point_create(0, 0);

    // Create a new line segment
    LineSegment *ls = line_segment_create(p1, point_create(1, 1));

    // Create a new polygon
    Polygon *poly = polygon_create(4);
    poly->vertices[0] = *point_create(0, 0);
    poly->vertices[1] = *point_create(1, 0);
    poly->vertices[2] = *point_create(1, 1);
    poly->vertices[3] = *point_create(0, 1);

    // Print the distance between the two points
    printf("Distance between the two points: %f\n", point_distance(p1, point_create(1, 1)));

    // Print the length of the line segment
    printf("Length of the line segment: %f\n", line_segment_length(ls));

    // Print the area of the polygon
    printf("Area of the polygon: %f\n", polygon_area(poly));

    // Check if the point is inside the polygon
    printf("Point is inside the polygon: %d\n", point_in_polygon(point_create(0.5, 0.5), poly));

    // Free the memory allocated for the point, line segment, and polygon
    point_free(p1);
    line_segment_free(ls);
    polygon_free(poly);

    return 0;
}