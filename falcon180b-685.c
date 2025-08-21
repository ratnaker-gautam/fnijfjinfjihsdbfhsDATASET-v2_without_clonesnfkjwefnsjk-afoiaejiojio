//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX 10
#define PI 3.14159265358979323846

// function to calculate the area of a circle
float area(float r) {
    return PI * r * r;
}

// function to calculate the perimeter of a circle
float perimeter(float r) {
    return 2 * PI * r;
}

// function to calculate the volume of a sphere
float volume(float r) {
    return (4.0 / 3.0) * PI * r * r * r;
}

// function to calculate the surface area of a sphere
float surface_area(float r) {
    return 4 * PI * r * r;
}

// function to calculate the hypotenuse of a right triangle
float hypotenuse(float a, float b) {
    return sqrt(pow(a, 2) + pow(b, 2));
}

int main() {
    int i, j, choice;
    float num1, num2, result;

    // prompt user to select operation
    printf("Enter your choice:\n");
    printf("1. Area of Circle\n2. Perimeter of Circle\n3. Volume of Sphere\n4. Surface Area of Sphere\n5. Hypotenuse of Right Triangle\n");
    scanf("%d", &choice);

    // perform selected operation
    switch (choice) {
        case 1:
            printf("Enter the radius of the circle: ");
            scanf("%f", &num1);
            result = area(num1);
            printf("The area of the circle is %.2f\n", result);
            break;
        case 2:
            printf("Enter the radius of the circle: ");
            scanf("%f", &num1);
            result = perimeter(num1);
            printf("The perimeter of the circle is %.2f\n", result);
            break;
        case 3:
            printf("Enter the radius of the sphere: ");
            scanf("%f", &num1);
            result = volume(num1);
            printf("The volume of the sphere is %.2f\n", result);
            break;
        case 4:
            printf("Enter the radius of the sphere: ");
            scanf("%f", &num1);
            result = surface_area(num1);
            printf("The surface area of the sphere is %.2f\n", result);
            break;
        case 5:
            printf("Enter the length of side a: ");
            scanf("%f", &num1);
            printf("Enter the length of side b: ");
            scanf("%f", &num2);
            result = hypotenuse(num1, num2);
            printf("The hypotenuse of the right triangle is %.2f\n", result);
            break;
        default:
            printf("Invalid choice\n");
    }

    return 0;
}