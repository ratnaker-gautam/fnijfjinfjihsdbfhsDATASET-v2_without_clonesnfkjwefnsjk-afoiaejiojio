//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Constants
#define PI 3.14159265
#define TWO_PI (2 * PI)

// Function prototypes
void draw_line(double x1, double y1, double x2, double y2);
void draw_circle(double x, double y, double radius);
void draw_triangle(double x1, double y1, double x2, double y2, double x3, double y3);
void draw_square(double x, double y, double side_length);
void draw_rectangle(double x, double y, double width, double height);
void draw_pentagon(double x, double y, double radius);
void draw_hexagon(double x, double y, double radius);
void draw_heptagon(double x, double y, double radius);
void draw_octagon(double x, double y, double radius);
void draw_nonagon(double x, double y, double radius);
void draw_decagon(double x, double y, double radius);

// Main function
int main() {
    // Draw a line
    draw_line(0, 0, 100, 100);

    // Draw a circle
    draw_circle(50, 50, 25);

    // Draw a triangle
    draw_triangle(0, 0, 100, 100, 50, 50);

    // Draw a square
    draw_square(50, 50, 50);

    // Draw a rectangle
    draw_rectangle(50, 50, 100, 50);

    // Draw a pentagon
    draw_pentagon(50, 50, 25);

    // Draw a hexagon
    draw_hexagon(50, 50, 25);

    // Draw a heptagon
    draw_heptagon(50, 50, 25);

    // Draw an octagon
    draw_octagon(50, 50, 25);

    // Draw a nonagon
    draw_nonagon(50, 50, 25);

    // Draw a decagon
    draw_decagon(50, 50, 25);

    return 0;
}

// Function to draw a line
void draw_line(double x1, double y1, double x2, double y2) {
    printf("drawLine({x1: %f, y1: %f}, {x2: %f, y2: %f})\n", x1, y1, x2, y2);
}

// Function to draw a circle
void draw_circle(double x, double y, double radius) {
    printf("drawCircle({x: %f, y: %f}, %f)\n", x, y, radius);
}

// Function to draw a triangle
void draw_triangle(double x1, double y1, double x2, double y2, double x3, double y3) {
    printf("drawTriangle({x1: %f, y1: %f}, {x2: %f, y2: %f}, {x3: %f, y3: %f})\n", x1, y1, x2, y2, x3, y3);
}

// Function to draw a square
void draw_square(double x, double y, double side_length) {
    printf("drawSquare({x: %f, y: %f}, %f)\n", x, y, side_length);
}

// Function to draw a rectangle
void draw_rectangle(double x, double y, double width, double height) {
    printf("drawRectange({x: %f, y: %f}, %f, %f)\n", x, y, width, height);
}

// Function to draw a pentagon
void draw_pentagon(double x, double y, double radius) {
    printf("drawPentagon({x: %f, y: %f}, %f)\n", x, y, radius);
}

// Function to draw a hexagon
void draw_hexagon(double x, double y, double radius) {
    printf("drawHexagon({x: %f, y: %f}, %f)\n", x, y, radius);
}

// Function to draw a heptagon
void draw_heptagon(double x, double y, double radius) {
    printf("drawHeptagon({x: %f, y: %f}, %f)\n", x, y, radius);
}

// Function to draw an octagon
void draw_octagon(double x, double y, double radius) {
    printf("drawOctagon({x: %f, y: %f}, %f)\n", x, y, radius);
}

// Function to draw a nonagon
void draw_nonagon(double x, double y, double radius) {
    printf("drawNonagon({x: %f, y: %f}, %f)\n", x, y, radius);
}

// Function to draw a decagon
void draw_decagon(double x, double y, double radius) {
    printf("drawDecagon({x: %f, y: %f}, %f)\n", x, y, radius);
}