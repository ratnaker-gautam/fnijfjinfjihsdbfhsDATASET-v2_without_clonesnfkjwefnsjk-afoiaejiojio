//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Function prototypes
double calculate_polygon_area(int sides, double length);
double calculate_star_area(double a, double b);
double calculate_squircle_area(double side);
void print_jokes();

int main() {
    printf("Welcome to the Funky Shape Area Calculator!\n");
    printf("Prepare yourself: Geometry has never been so funny!\n");

    print_jokes();

    // Regular Polygon Area Calculation
    int sides;
    double length;
    printf("\nLet's begin with a regular polygon.\n");
    printf("How many sides does your polygon have? ");
    scanf("%d", &sides);
    printf("What's the length of each side? ");
    scanf("%lf", &length);

    double polygon_area = calculate_polygon_area(sides, length);
    printf("The area of your polygon is: %.2f (Don't forget to keep it regular!)\n", polygon_area);

    // Star Area Calculation
    printf("\nNow, let's calculate something totally impractical—a star!\n");
    double a, b;
    printf("Enter the length of the outer star points: ");
    scanf("%lf", &a);
    printf("Enter the length of the inner points (the 'I give up' part): ");
    scanf("%lf", &b);

    double star_area = calculate_star_area(a, b);
    printf("The area of your star is: %.2f (Twinkle, twinkle, little star)\n", star_area);

    // Squircle Area Calculation
    printf("\nOh wait, time to get squarish and circular!\n");
    double side;
    printf("How big is your squircle? Side length: ");
    scanf("%lf", &side);

    double squircle_area = calculate_squircle_area(side);
    printf("The area of your squircle is: %.2f (The result of an eternal love between a square and a circle!)\n", squircle_area);

    printf("\nThanks for playing with shapes! Remember, every shape is beautiful in their own way!\n");
    return 0;
}

// Function to calculate the area of a regular polygon
double calculate_polygon_area(int sides, double length) {
    if (sides < 3) {
        printf("A shape with less than 3 sides isn't really a shape... it's just a sad line!\n");
        return 0;
    }
    double area = (sides * pow(length, 2)) / (4 * tan(PI / sides));
    return area;
}

// Function to calculate the area of a star shape
double calculate_star_area(double a, double b) {
    // Here we use a rough estimate of the star's area
    double area = (5 * a * a + 4 * b * b) / 2; // Crazy star math!
    return area;
}

// Function to calculate the area of a squircle
double calculate_squircle_area(double side) {
    double r = side / 2;
    double area = pow(r, 2) * (2 * PI/4) + r*r;
    return area; // More like a square than a circle!
}

// Function to print some jokes
void print_jokes() {
    printf("Why was the obtuse angle always so sad? Because it was never right!\n");
    printf("Parallel lines have so much in common. It’s a shame they’ll never meet!\n");
    printf("What’s a math teacher's favorite place in NYC? Times Square!\n");
}