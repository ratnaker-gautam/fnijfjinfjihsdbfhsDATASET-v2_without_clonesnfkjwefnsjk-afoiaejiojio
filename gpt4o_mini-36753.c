//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point *points;
    int size;
    int capacity;
} PointArray;

PointArray* createPointArray(int capacity) {
    PointArray *arr = (PointArray*)malloc(sizeof(PointArray));
    arr->size = 0;
    arr->capacity = capacity;
    arr->points = (Point*)malloc(sizeof(Point) * capacity);
    return arr;
}

void freePointArray(PointArray *arr) {
    free(arr->points);
    free(arr);
}

void addPoint(PointArray *arr, double x, double y) {
    if (arr->size >= arr->capacity) {
        arr->capacity *= 2;
        arr->points = (Point*)realloc(arr->points, sizeof(Point) * arr->capacity);
    }
    arr->points[arr->size].x = x;
    arr->points[arr->size].y = y;
    arr->size++;
}

void printPoints(const PointArray *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("Point %d: (%.2f, %.2f)\n", i + 1, arr->points[i].x, arr->points[i].y);
    }
}

double calculateDistance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

double calculatePerimeter(const PointArray *arr) {
    double perimeter = 0.0;

    if (arr->size < 2) return perimeter;

    for (int i = 0; i < arr->size - 1; i++) {
        perimeter += calculateDistance(arr->points[i], arr->points[i + 1]);
    }
    perimeter += calculateDistance(arr->points[0], arr->points[arr->size - 1]); // Closing the polygon
    return perimeter;
}

double calculateArea(const PointArray *arr) {
    double area = 0.0;

    for (int i = 0; i < arr->size; i++) {
        int next = (i + 1) % arr->size;
        area += (arr->points[i].x * arr->points[next].y) - (arr->points[next].x * arr->points[i].y);
    }
    return fabs(area) / 2.0;
}

int main() {
    PointArray *points = createPointArray(5);
    double x, y;

    printf("Enter the coordinates of the points (x y), type 'exit' to finish:\n");

    while (1) {
        char input[100];
        if (fgets(input, sizeof(input), stdin) != NULL) {
            if (strcmp(input, "exit\n") == 0) break;
            if (sscanf(input, "%lf %lf", &x, &y) == 2) {
                addPoint(points, x, y);
            } else {
                printf("Invalid input. Please enter coordinates as 'x y'.\n");
            }
        }
    }

    printf("\nYou've entered the following points:\n");
    printPoints(points);

    double perimeter = calculatePerimeter(points);
    double area = calculateArea(points);

    printf("\nPerimeter of the polygon: %.2f\n", perimeter);
    printf("Area of the polygon: %.2f\n", area);

    freePointArray(points);
    return 0;
}