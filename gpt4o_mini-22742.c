//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: modular
#include <stdio.h>
#include <math.h>

#define MAX_POINTS 100

// Point structure to hold the coordinates
typedef struct {
    double x;
    double y;
} Point;

// Function prototypes
void readPoints(Point points[], int *n);
void printPoints(Point points[], int n);
double calculateDistance(Point p1, Point p2);
double calculatePerimeter(Point points[], int n);
double calculateArea(Point points[], int n);
void findConvexHull(Point points[], int n, Point hull[], int *hullSize);
void printHull(Point hull[], int hullSize);
int orientation(Point p, Point q, Point r);
void swap(Point *a, Point *b);

// Main function
int main() {
    Point points[MAX_POINTS];
    int n;
    Point hull[MAX_POINTS];
    int hullSize;

    readPoints(points, &n);

    printf("Entered Points:\n");
    printPoints(points, n);

    double perimeter = calculatePerimeter(points, n);
    printf("Perimeter of the polygon: %.2f\n", perimeter);

    double area = calculateArea(points, n);
    printf("Area of the polygon: %.2f\n", area);

    findConvexHull(points, n, hull, &hullSize);
    printf("Convex Hull:\n");
    printHull(hull, hullSize);

    return 0;
}

// Function to read points from the user
void readPoints(Point points[], int *n) {
    printf("Enter the number of points: ");
    scanf("%d", n);
    for (int i = 0; i < *n; i++) {
        printf("Enter coordinates for point %d (x y): ", i + 1);
        scanf("%lf %lf", &points[i].x, &points[i].y);
    }
}

// Function to print points
void printPoints(Point points[], int n) {
    for (int i = 0; i < n; i++) {
        printf("Point %d: (%.2f, %.2f)\n", i + 1, points[i].x, points[i].y);
    }
}

// Function to calculate the distance between two points
double calculateDistance(Point p1, Point p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

// Function to calculate the perimeter of a polygon
double calculatePerimeter(Point points[], int n) {
    double perimeter = 0.0;
    for (int i = 0; i < n; i++) {
        perimeter += calculateDistance(points[i], points[(i + 1) % n]);
    }
    return perimeter;
}

// Function to calculate the area of a polygon using the shoelace formula
double calculateArea(Point points[], int n) {
    double area = 0.0;
    for (int i = 0; i < n; i++) {
        area += points[i].x * points[(i + 1) % n].y;
        area -= points[(i + 1) % n].x * points[i].y;
    }
    return fabs(area) / 2.0;
}

// Function to find the convex hull using the Gift Wrapping algorithm
void findConvexHull(Point points[], int n, Point hull[], int *hullSize) {
    int l = 0;
    for (int i = 1; i < n; i++) {
        if (points[i].x < points[l].x) {
            l = i;
        }
    }

    int p = l, q;
    *hullSize = 0;

    do {
        hull[(*hullSize)++] = points[p];
        q = (p + 1) % n;
        
        for (int i = 0; i < n; i++) {
            if (orientation(points[p], points[i], points[q]) == 2) {
                q = i;
            }
        }
        p = q;
    } while (p != l);
}

// Function to print the convex hull
void printHull(Point hull[], int hullSize) {
    for (int i = 0; i < hullSize; i++) {
        printf("Hull Point %d: (%.2f, %.2f)\n", i + 1, hull[i].x, hull[i].y);
    }
}

// Function to determine the orientation of three points
int orientation(Point p, Point q, Point r) {
    double val = (q.y - p.y) * (r.x - q.x) - (q.x - p.x) * (r.y - q.y);
    if (val == 0) return 0;  // collinear
    return (val > 0) ? 1 : 2; // clock or counterclockwise
}

// Function to swap two points (not used in this version)
void swap(Point *a, Point *b) {
    Point temp = *a;
    *a = *b;
    *b = temp;
}