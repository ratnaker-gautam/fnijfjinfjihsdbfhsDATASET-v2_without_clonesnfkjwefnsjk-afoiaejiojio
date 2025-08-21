//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: standalone
#include <stdio.h>
#include <math.h>

// Function to calculate the area of a triangle using Heron's formula
double triangleArea(double a, double b, double c) {
    double s = (a + b + c) / 2; // semi-perimeter
    return sqrt(s * (s - a) * (s - b) * (s - c));
}

// Function to calculate the area of a rectangle
double rectangleArea(double length, double width) {
    return length * width;
}

// Function to calculate the area of a circle
double circleArea(double radius) {
    return M_PI * radius * radius; // M_PI is a constant defined in math.h
}

// Function to check if a point (px, py) is inside a triangle defined by points (x1, y1), (x2, y2), (x3, y3)
int isPointInTriangle(double px, double py, double x1, double y1, double x2, double y2, double x3, double y3) {
    double areaOriginal = triangleArea(
        sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2)),
        sqrt(pow(x3 - x2, 2) + pow(y3 - y2, 2)),
        sqrt(pow(x1 - x3, 2) + pow(y1 - y3, 2))
    );

    double area1 = triangleArea(
        sqrt(pow(x1 - px, 2) + pow(y1 - py, 2)),
        sqrt(pow(x2 - px, 2) + pow(y2 - py, 2)),
        sqrt(pow(px - x3, 2) + pow(py - y3, 2))
    );

    double area2 = triangleArea(
        sqrt(pow(x1 - x2, 2) + pow(y1 - y2, 2)),
        sqrt(pow(x2 - px, 2) + pow(y2 - py, 2)),
        sqrt(pow(px - x1, 2) + pow(py - y1, 2))
    );

    double area3 = triangleArea(
        sqrt(pow(x3 - x2, 2) + pow(y3 - y2, 2)),
        sqrt(pow(x2 - px, 2) + pow(y2 - py, 2)),
        sqrt(pow(px - x3, 2) + pow(py - y3, 2))
    );

    return fabs(areaOriginal - (area1 + area2 + area3)) < 1e-9; // A small epsilon to account for floating point precision
}

int main() {
    int choice;
    printf("Choose an option:\n");
    printf("1. Area of a Triangle\n");
    printf("2. Area of a Rectangle\n");
    printf("3. Area of a Circle\n");
    printf("4. Check if a point is inside a Triangle\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1: {
            double a, b, c;
            printf("Enter lengths of sides a, b and c: ");
            scanf("%lf %lf %lf", &a, &b, &c);
            printf("Area of the triangle: %.2lf\n", triangleArea(a, b, c));
            break;
        }
        case 2: {
            double length, width;
            printf("Enter length and width of the rectangle: ");
            scanf("%lf %lf", &length, &width);
            printf("Area of the rectangle: %.2lf\n", rectangleArea(length, width));
            break;
        }
        case 3: {
            double radius;
            printf("Enter radius of the circle: ");
            scanf("%lf", &radius);
            printf("Area of the circle: %.2lf\n", circleArea(radius));
            break;
        }
        case 4: {
            double px, py;
            double x1, y1, x2, y2, x3, y3;

            printf("Enter coordinates of the triangle vertices (x1, y1), (x2, y2), (x3, y3): ");
            scanf("%lf %lf %lf %lf %lf %lf", &x1, &y1, &x2, &y2, &x3, &y3);
            printf("Enter coordinates of the point (px, py): ");
            scanf("%lf %lf", &px, &py);

            if (isPointInTriangle(px, py, x1, y1, x2, y2, x3, y3)) {
                printf("The point is inside the triangle.\n");
            } else {
                printf("The point is outside the triangle.\n");
            }
            break;
        }
        default:
            printf("Invalid choice!\n");
    }

    return 0;
}