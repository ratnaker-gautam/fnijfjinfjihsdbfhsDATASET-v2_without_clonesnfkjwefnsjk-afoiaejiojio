//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: authentic
#include <stdio.h>
#include <math.h>

typedef struct _Point {
    double x;
    double y;
} Point;

typedef struct _Line {
    Point p1;
    Point p2;
} Line;

typedef struct _Circle {
    Point center;
    double radius;
} Circle;

// Function to calculate the distance between two points
double distance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Function to check if a point is on a line
int point_on_line(Point p, Line l) {
    // Calculate the distance between the point and the two endpoints of the line
    double d1 = distance(p, l.p1);
    double d2 = distance(p, l.p2);
    
    // If the sum of the distances is equal to the length of the line, then the point is on the line
    return d1 + d2 == distance(l.p1, l.p2);
}

// Function to check if two lines intersect
int lines_intersect(Line l1, Line l2) {
    // Check if the lines are parallel
    if (l1.p1.x == l1.p2.x && l2.p1.x == l2.p2.x) {
        return 0;
    }
    
    // Calculate the slope of each line
    double m1 = (l1.p2.y - l1.p1.y) / (l1.p2.x - l1.p1.x);
    double m2 = (l2.p2.y - l2.p1.y) / (l2.p2.x - l2.p1.x);
    
    // Check if the lines are perpendicular
    if (m1 * m2 == -1) {
        // Calculate the point of intersection
        double x = ((l1.p1.x * m1 - l1.p1.y) - (l2.p1.x * m2 - l2.p1.y)) / (m1 - m2);
        double y = (l1.p1.y - m1 * l1.p1.x - (l2.p1.y - m2 * l2.p1.x)) / (m1 - m2);
        
        // Check if the point of intersection is on both lines
        return point_on_line((Point){x, y}, l1) && point_on_line((Point){x, y}, l2);
    }
    
    // The lines do not intersect
    return 0;
}

// Function to check if a point is inside a circle
int point_in_circle(Point p, Circle c) {
    return distance(p, c.center) < c.radius;
}

// Function to check if two circles intersect
int circles_intersect(Circle c1, Circle c2) {
    return distance(c1.center, c2.center) < c1.radius + c2.radius;
}

int main() {
    // Define two points
    Point p1 = {0, 0};
    Point p2 = {1, 1};
    
    // Define a line
    Line l = {p1, p2};
    
    // Define a circle
    Circle c = {{0.5, 0.5}, 0.5};
    
    // Check if the point is on the line
    if (point_on_line(p1, l)) {
        printf("The point (%f, %f) is on the line.\n", p1.x, p1.y);
    } else {
        printf("The point (%f, %f) is not on the line.\n", p1.x, p1.y);
    }
    
    // Check if the lines intersect
    if (lines_intersect(l, l)) {
        printf("The lines intersect.\n");
    } else {
        printf("The lines do not intersect.\n");
    }
    
    // Check if the point is inside the circle
    if (point_in_circle(p1, c)) {
        printf("The point (%f, %f) is inside the circle.\n", p1.x, p1.y);
    } else {
        printf("The point (%f, %f) is not inside the circle.\n", p1.x, p1.y);
    }
    
    // Check if the circles intersect
    if (circles_intersect(c, c)) {
        printf("The circles intersect.\n");
    } else {
        printf("The circles do not intersect.\n");
    }
    
    return 0;
}