//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
void display_menu();
void calculate_area();
void calculate_perimeter();
void calculate_volume();
void calculate_circle_area(float radius);
void calculate_rectangle_area(float length, float width);
void calculate_triangle_area(float base, float height);
void calculate_cube_volume(float side);
void calculate_sphere_volume(float radius);
void calculate_cylinder_volume(float radius, float height);

int main() {
    int choice;

    while (1) {
        display_menu();
        printf("Enter your choice (1-6, 0 to exit): ");
        scanf("%d", &choice);

        switch (choice) {
            case 0:
                printf("Exiting program.\n");
                exit(0);
            case 1:
                calculate_area();
                break;
            case 2:
                calculate_perimeter();
                break;
            case 3:
                calculate_volume();
                break;
            default:
                printf("Invalid choice. Please select a valid option.\n");
        }
    }

    return 0;
}

void display_menu() {
    printf("\n--- Geometry Calculator ---\n");
    printf("1. Calculate Area\n");
    printf("2. Calculate Perimeter\n");
    printf("3. Calculate Volume\n");
    printf("0. Exit\n");
}

void calculate_area() {
    int shape_choice;
    printf("\nSelect a shape to calculate area:\n");
    printf("1. Circle\n");
    printf("2. Rectangle\n");
    printf("3. Triangle\n");
    printf("Enter your choice (1-3): ");
    scanf("%d", &shape_choice);

    float area;
    switch (shape_choice) {
        case 1: // Circle
            printf("Enter radius: ");
            float radius;
            scanf("%f", &radius);
            area = M_PI * radius * radius;
            printf("Area of the Circle: %.2f\n", area);
            break;
        case 2: // Rectangle
            printf("Enter length and width: ");
            float length, width;
            scanf("%f %f", &length, &width);
            area = length * width;
            printf("Area of the Rectangle: %.2f\n", area);
            break;
        case 3: // Triangle
            printf("Enter base and height: ");
            float base, height;
            scanf("%f %f", &base, &height);
            area = 0.5 * base * height;
            printf("Area of the Triangle: %.2f\n", area);
            break;
        default:
            printf("Invalid choice.\n");
    }
}

void calculate_perimeter() {
    int shape_choice;
    printf("\nSelect a shape to calculate perimeter:\n");
    printf("1. Circle\n");
    printf("2. Rectangle\n");
    printf("3. Triangle\n");
    printf("Enter your choice (1-3): ");
    scanf("%d", &shape_choice);

    float perimeter;
    switch (shape_choice) {
        case 1: // Circle
            printf("Enter radius: ");
            float radius;
            scanf("%f", &radius);
            perimeter = 2 * M_PI * radius;
            printf("Perimeter of the Circle: %.2f\n", perimeter);
            break;
        case 2: // Rectangle
            printf("Enter length and width: ");
            float length, width;
            scanf("%f %f", &length, &width);
            perimeter = 2 * (length + width);
            printf("Perimeter of the Rectangle: %.2f\n", perimeter);
            break;
        case 3: // Triangle
            printf("Enter lengths of three sides: ");
            float a, b, c;
            scanf("%f %f %f", &a, &b, &c);
            perimeter = a + b + c;
            printf("Perimeter of the Triangle: %.2f\n", perimeter);
            break;
        default:
            printf("Invalid choice.\n");
    }
}

void calculate_volume() {
    int shape_choice;
    printf("\nSelect a shape to calculate volume:\n");
    printf("1. Cube\n");
    printf("2. Sphere\n");
    printf("3. Cylinder\n");
    printf("Enter your choice (1-3): ");
    scanf("%d", &shape_choice);

    float volume;
    switch (shape_choice) {
        case 1: // Cube
            printf("Enter side length: ");
            float side;
            scanf("%f", &side);
            volume = pow(side, 3);
            printf("Volume of the Cube: %.2f\n", volume);
            break;
        case 2: // Sphere
            printf("Enter radius: ");
            float radius;
            scanf("%f", &radius);
            volume = (4.0 / 3.0) * M_PI * pow(radius, 3);
            printf("Volume of the Sphere: %.2f\n", volume);
            break;
        case 3: // Cylinder
            printf("Enter radius and height: ");
            float base_radius, height;
            scanf("%f %f", &base_radius, &height);
            volume = M_PI * pow(base_radius, 2) * height;
            printf("Volume of the Cylinder: %.2f\n", volume);
            break;
        default:
            printf("Invalid choice.\n");
    }
}