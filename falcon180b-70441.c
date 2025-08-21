//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: energetic
#include <stdio.h>
#include <math.h>

// Define a function to calculate the area of a circle
double circle_area(double radius) {
    return M_PI * radius * radius;
}

// Define a function to calculate the perimeter of a circle
double circle_perimeter(double radius) {
    return 2 * M_PI * radius;
}

// Define a function to calculate the volume of a sphere
double sphere_volume(double radius) {
    return (4.0 / 3.0) * M_PI * radius * radius * radius;
}

// Define a function to calculate the surface area of a sphere
double sphere_surface_area(double radius) {
    return 4 * M_PI * radius * radius;
}

// Define a function to calculate the hypotenuse of a right triangle
double hypotenuse(double side1, double side2) {
    return sqrt(side1 * side1 + side2 * side2);
}

// Define a function to calculate the distance between two points in 3D space
double distance_3d(double x1, double y1, double z1, double x2, double y2, double z2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2) + pow(z2 - z1, 2));
}

int main() {
    double radius1, radius2, perimeter, area, volume, surface_area, hypotenuse_length, distance;

    printf("Enter the radius of a circle: ");
    scanf("%lf", &radius1);

    perimeter = circle_perimeter(radius1);
    area = circle_area(radius1);
    volume = sphere_volume(radius1);
    surface_area = sphere_surface_area(radius1);

    printf("\nPerimeter of the circle: %lf\n", perimeter);
    printf("Area of the circle: %lf\n", area);
    printf("Volume of the sphere: %lf\n", volume);
    printf("Surface area of the sphere: %lf\n", surface_area);

    printf("\nEnter the radius of another circle: ");
    scanf("%lf", &radius2);

    hypotenuse_length = hypotenuse(radius1, radius2);
    distance = distance_3d(0, 0, 0, radius1, 0, 0);

    printf("\nHypotenuse length between the centers of the circles: %lf\n", hypotenuse_length);
    printf("Distance between the centers of the circles: %lf\n", distance);

    return 0;
}