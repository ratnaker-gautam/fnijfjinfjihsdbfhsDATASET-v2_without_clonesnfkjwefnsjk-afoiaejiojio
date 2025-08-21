//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structure to represent a point in 2D space
typedef struct {
    double x;
    double y;
} Point;

// Function to calculate the distance between two points
double distance(Point a, Point b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

// Function to check the orientation of the triplet (p, q, r)
// Returns:
// 0 --> p, q and r are collinear
// 1 --> Clockwise
// 2 --> Counterclockwise
int orientation(Point p, Point q, Point r) {
    double val = (q.y - p.y) * (r.x - q.x) - (q.x - p.x) * (r.y - q.y);
    if (val == 0) return 0;  // Collinear
    return (val > 0) ? 1 : 2; // Clock or counterclock wise
}

// Function to check if point q lies on line segment 'pr'
int onSegment(Point p, Point q, Point r) {
    if (q.x <= fmax(p.x, r.x) && q.x >= fmin(p.x, r.x) &&
        q.y <= fmax(p.y, r.y) && q.y >= fmin(p.y, r.y)) {
        return 1;
    }
    return 0;
}

// Function to check if two line segments intersect
int doIntersect(Point p1, Point q1, Point p2, Point q2) {
    int o1 = orientation(p1, q1, p2);
    int o2 = orientation(p1, q1, q2);
    int o3 = orientation(p2, q2, p1);
    int o4 = orientation(p2, q2, q1);
    
    // General case
    if (o1 != o2 && o3 != o4) {
        return 1;
    }
    
    // Special Cases
    if (o1 == 0 && onSegment(p1, p2, q1)) return 1;
    if (o2 == 0 && onSegment(p1, q2, q1)) return 1;
    if (o3 == 0 && onSegment(p2, p1, q2)) return 1;
    if (o4 == 0 && onSegment(p2, q1, q2)) return 1;
    
    return 0; // Doesn't fall in any of the above cases
}

// Function to calculate the area of triangle
double area(Point a, Point b, Point c) {
    return fabs((a.x*(b.y-c.y) + b.x*(c.y-a.y) + c.x*(a.y-b.y)) / 2.0);
}

// Function to check if two triangles intersect
int doTrianglesIntersect(Point A1, Point A2, Point A3, Point B1, Point B2, Point B3) {
    // Check if any of the sides of triangle A intersect with any of the sides of triangle B
    if (doIntersect(A1, A2, B1, B2) || doIntersect(A1, A2, B2, B3) ||
        doIntersect(A1, A2, B3, B1) || doIntersect(A2, A3, B1, B2) ||
        doIntersect(A2, A3, B2, B3) || doIntersect(A2, A3, B3, B1) ||
        doIntersect(A3, A1, B1, B2) || doIntersect(A3, A1, B2, B3) ||
        doIntersect(A3, A1, B3, B1)) {
        return 1; // Triangles intersect
    }
    
    // Check if any vertex of one triangle lies inside the other triangle
    double totalAreaA = area(A1, A2, A3);
    double totalAreaB = area(B1, B2, B3);
    
    double area1 = area(B1, B2, A1);
    double area2 = area(B1, B2, A2);
    double area3 = area(B1, B2, A3);
    
    if (fabs(totalAreaA - (area1 + area2 + area3)) < 1e-6) {
        return 1; // A1 is inside B
    }
    
    area1 = area(A1, A2, B1);
    area2 = area(A1, A2, B2);
    area3 = area(A1, A2, B3);
    
    if (fabs(totalAreaB - (area1 + area2 + area3)) < 1e-6) {
        return 1; // B1 is inside A
    }

    return 0; // No intersection found
}

int main() {
    Point A1 = {0, 0};
    Point A2 = {4, 0};
    Point A3 = {2, 3};
    
    Point B1 = {1, 1};
    Point B2 = {5, 1};
    Point B3 = {3, 4};
    
    if (doTrianglesIntersect(A1, A2, A3, B1, B2, B3)) {
        printf("The triangles intersect.\n");
    } else {
        printf("The triangles do not intersect.\n");
    }

    return 0;
}