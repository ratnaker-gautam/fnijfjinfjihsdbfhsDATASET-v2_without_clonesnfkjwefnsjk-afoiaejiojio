//Falcon2-11B DATASET v1.0 Category: Image Editor ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to add two numbers
int add(int a, int b) {
    return a + b;
}

// Function to multiply two numbers
int multiply(int a, int b) {
    return a * b;
}

// Function to calculate the square of a number
int square(int a) {
    return a * a;
}

// Function to calculate the square root of a number
float squareRoot(float a) {
    return sqrt(a);
}

// Function to draw a line on the screen
void drawLine(int x1, int y1, int x2, int y2) {
    // Draw a line from (x1, y1) to (x2, y2)
    printf("Drawing a line from (%d, %d) to (%d, %d)\n", x1, y1, x2, y2);
}

// Function to fill a rectangle on the screen
void fillRect(int x, int y, int width, int height) {
    // Fill the rectangle from (x, y) to (x+width, y+height)
    printf("Filling a rectangle from (%d, %d) to (%d, %d)\n", x, y, x+width, y+height);
}

// Function to draw a circle on the screen
void drawCircle(int x, int y, int radius) {
    // Draw a circle centered at (x, y) with radius "radius"
    printf("Drawing a circle centered at (%d, %d) with radius %d\n", x, y, radius);
}

// Function to draw a triangle on the screen
void drawTriangle(int x1, int y1, int x2, int y2, int x3, int y3) {
    // Draw a triangle with vertices (x1, y1), (x2, y2), and (x3, y3)
    printf("Drawing a triangle with vertices (%d, %d), (%d, %d), and (%d, %d)\n", x1, y1, x2, y2, x3, y3);
}

int main() {
    // Create an image with dimensions 100x100
    int image[100][100];

    // Fill the image with random values between 0 and 255
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            image[i][j] = (rand() % 256) + 1;
        }
    }

    // Display the image
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            printf(" %3d ", image[i][j]);
        }
        printf("\n");
    }

    // Draw a line from (0, 0) to (100, 100)
    drawLine(0, 0, 100, 100);

    // Fill a rectangle from (10, 10) to (50, 50)
    fillRect(10, 10, 50, 50);

    // Draw a circle centered at (50, 50) with radius 20
    drawCircle(50, 50, 20);

    // Draw a triangle with vertices (0, 0), (50, 50), and (100, 100)
    drawTriangle(0, 0, 50, 50, 100, 100);

    return 0;
}