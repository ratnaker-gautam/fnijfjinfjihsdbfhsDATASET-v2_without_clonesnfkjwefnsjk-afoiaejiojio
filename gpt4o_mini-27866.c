//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: medieval
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point vertex1;
    Point vertex2;
    Point vertex3;
} Triangle;

double calculate_area(Triangle tri) {
    // Using the shoelace formula to calculate the area of a triangle
    return fabs((tri.vertex1.x * (tri.vertex2.y - tri.vertex3.y) +
                  tri.vertex2.x * (tri.vertex3.y - tri.vertex1.y) +
                  tri.vertex3.x * (tri.vertex1.y - tri.vertex2.y)) / 2.0);
}

float calculate_perimeter(Triangle tri) {
    double side1 = sqrt(pow(tri.vertex2.x - tri.vertex1.x, 2) + pow(tri.vertex2.y - tri.vertex1.y, 2));
    double side2 = sqrt(pow(tri.vertex3.x - tri.vertex2.x, 2) + pow(tri.vertex3.y - tri.vertex2.y, 2));
    double side3 = sqrt(pow(tri.vertex1.x - tri.vertex3.x, 2) + pow(tri.vertex1.y - tri.vertex3.y, 2));
    return side1 + side2 + side3;
}

void print_triangle(Triangle tri) {
    printf("Behold the coordinates of the triangle:\n");
    printf("Vertex 1: (%.2f, %.2f)\n", tri.vertex1.x, tri.vertex1.y);
    printf("Vertex 2: (%.2f, %.2f)\n", tri.vertex2.x, tri.vertex2.y);
    printf("Vertex 3: (%.2f, %.2f)\n", tri.vertex3.x, tri.vertex3.y);
}

void display_area_and_perimeter(Triangle tri) {
    double area = calculate_area(tri);
    float perimeter = calculate_perimeter(tri);
    printf("The area of this noble triangle is: %.2f\n", area);
    printf("The perimeter of this magnificent triangle is: %.2f\n", perimeter);
}

int main() {
    printf("Greetings, noble sirs and fair maidens of the coded realm!\n");
    printf("Pray, enter the coordinates of yonder triangle.\n");

    Triangle tri;

    printf("Vertex 1 (x y): ");
    scanf("%lf %lf", &tri.vertex1.x, &tri.vertex1.y);
    
    printf("Vertex 2 (x y): ");
    scanf("%lf %lf", &tri.vertex2.x, &tri.vertex2.y);
    
    printf("Vertex 3 (x y): ");
    scanf("%lf %lf", &tri.vertex3.x, &tri.vertex3.y);

    print_triangle(tri);
    display_area_and_perimeter(tri);

    printf("Verily, may your calculations guide thee in this quest for knowledge!\n");

    return 0;
}