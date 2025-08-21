//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: Romeo and Juliet
#include <stdio.h>
#include <math.h>

// Struct to represent a point (lover's position)
typedef struct {
    double x;
    double y;
} Point;

// Function to calculate the distance between two points
double calculateDistance(Point a, Point b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

// Function to display romantic advice based on distance
void romanticAdvice(double distance) {
    if (distance < 1.0) {
        printf("Love is near! Embrace your passions!\n");
    } else if (distance < 5.0) {
        printf("Though miles apart, love remains true. Stay strong!\n");
    } else {
        printf("O, how the distance doth ache! Seek a way to unite.\n");
    }
}

// Function to simulate the lovers' perspective
void loversJourney() {
    Point romeo, juliet;
    
    // Introduce Characters
    printf("Enter the coordinates of Romeo (x y): ");
    scanf("%lf %lf", &romeo.x, &romeo.y);
    printf("Enter the coordinates of Juliet (x y): ");
    scanf("%lf %lf", &juliet.x, &juliet.y);
    
    // Calculate and display the distance
    double distance = calculateDistance(romeo, juliet);
    printf("The distance between Romeo and Juliet is: %.2f\n", distance);
    
    // Display romantic advice based on distance
    romanticAdvice(distance);
}

int main() {
    // Title of the program
    printf("***** A Tale of Two Lovers *****\n");
    printf("In fair Verona, where we lay our scene...\n");
    printf("Let the romance unfold in coordinates!\n");
    
    // Begin the journey of love
    loversJourney();
    
    // Final words
    printf("As our tale concludes, remember: Love conquers all distances!\n");
    return 0;
}