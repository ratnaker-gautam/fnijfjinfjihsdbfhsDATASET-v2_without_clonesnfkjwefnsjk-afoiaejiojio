//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: accurate
/*
 * This program implements some basic geometric algorithms, including:
 *
 * - Point in polygon test
 * - Line intersection test
 * - Polygon intersection test
 *
 * The program is written in C and uses the following data structures:
 *
 * - Point: A point in the plane is represented by a struct with two double-precision
 *   coordinates.
 * - Line: A line is represented by a struct with two endpoints.
 * - Polygon: A polygon is represented by a struct with an array of vertices.
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/*
 * Point structure
 */
typedef struct {
    double x;
    double y;
} Point;

/*
 * Line structure
 */
typedef struct {
    Point p1;
    Point p2;
} Line;

/*
 * Polygon structure
 */
typedef struct {
    int n;
    Point *vertices;
} Polygon;

/*
 * Function to create a new point
 */
Point *new_point(double x, double y) {
    Point *p = malloc(sizeof(Point));
    p->x = x;
    p->y = y;
    return p;
}

/*
 * Function to create a new line
 */
Line *new_line(Point *p1, Point *p2) {
    Line *l = malloc(sizeof(Line));
    l->p1 = *p1;
    l->p2 = *p2;
    return l;
}

/*
 * Function to create a new polygon
 */
Polygon *new_polygon(int n, Point *vertices) {
    Polygon *p = malloc(sizeof(Polygon));
    p->n = n;
    p->vertices = vertices;
    return p;
}

/*
 * Function to check if a point is inside a polygon
 */
int point_in_polygon(Point *p, Polygon *polygon) {
    int i, j, c = 0;
    for (i = 0, j = polygon->n - 1; i < polygon->n; j = i++) {
        if (((polygon->vertices[i].y <= p->y && p->y < polygon->vertices[j].y) ||
             (polygon->vertices[j].y <= p->y && p->y < polygon->vertices[i].y)) &&
            (p->x < (polygon->vertices[j].x - polygon->vertices[i].x) *
                         (p->y - polygon->vertices[i].y) /
                             (polygon->vertices[j].y - polygon->vertices[i].y) +
                         polygon->vertices[i].x))
            c = !c;
    }
    return c;
}

/*
 * Function to check if two lines intersect
 */
int line_intersection(Line *l1, Line *l2) {
    double x1 = l1->p1.x, y1 = l1->p1.y, x2 = l1->p2.x, y2 = l1->p2.y;
    double x3 = l2->p1.x, y3 = l2->p1.y, x4 = l2->p2.x, y4 = l2->p2.y;
    double d = (x1 - x2) * (y3 - y4) - (y1 - y2) * (x3 - x4);
    if (d == 0) return 0;  // parallel lines
    double t1 = ((x3 - x4) * (y1 - y3) - (y3 - y4) * (x1 - x3)) / d;
    double t2 = ((x1 - x2) * (y1 - y3) - (y1 - y2) * (x1 - x3)) / d;
    return (t1 >= 0 && t1 <= 1 && t2 >= 0 && t2 <= 1);
}

/*
 * Function to check if two polygons intersect
 */
int polygon_intersection(Polygon *p1, Polygon *p2) {
    int i, j;
    for (i = 0; i < p1->n; i++) {
        for (j = 0; j < p2->n; j++) {
            if (line_intersection(new_line(&p1->vertices[i], &p1->vertices[(i + 1) % p1->n]),
                                 new_line(&p2->vertices[j], &p2->vertices[(j + 1) % p2->n])))
                return 1;
        }
    }
    return 0;
}

/*
 * Main function
 */
int main(void) {
    // Create two polygons
    Polygon *p1 = new_polygon(4, (Point *[]){new_point(0, 0), new_point(10, 0), new_point(10, 10), new_point(0, 10)});
    Polygon *p2 = new_polygon(4, (Point *[]){new_point(5, 5), new_point(15, 5), new_point(15, 15), new_point(5, 15)});

    // Check if the polygons intersect
    if (polygon_intersection(p1, p2)) {
        printf("The polygons intersect.\n");
    } else {
        printf("The polygons do not intersect.\n");
    }

    // Free the polygons
    free(p1->vertices);
    free(p1);
    free(p2->vertices);
    free(p2);

    return 0;
}