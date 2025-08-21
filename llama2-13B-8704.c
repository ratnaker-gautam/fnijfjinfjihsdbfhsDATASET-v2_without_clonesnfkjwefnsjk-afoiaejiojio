//LLAMA2-13B DATASET v1.0 Category: Game ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

// Structure to represent a point on the screen
typedef struct {
    int x;
    int y;
} Point;

// Function to draw a point on the screen
void drawPoint(Point p) {
    // Calculate the position of the point on the screen
    int x = p.x * WINDOW_WIDTH / 100;
    int y = p.y * WINDOW_HEIGHT / 100;

    // Draw a small circle at the point
    printf("circle (%d, %d) radius 5\n", x, y);
}

// Function to draw a line connecting two points
void drawLine(Point start, Point end) {
    // Calculate the position of the start and end points on the screen
    int startX = start.x * WINDOW_WIDTH / 100;
    int startY = start.y * WINDOW_HEIGHT / 100;
    int endX = end.x * WINDOW_WIDTH / 100;
    int endY = end.y * WINDOW_HEIGHT / 100;

    // Draw a line connecting the start and end points
    printf("line %d %d %d %d\n", startX, startY, endX, endY);
}

// Function to draw a rectangle with a random size and position
void drawRectangle() {
    // Generate a random size and position for the rectangle
    int width = rand() % 50 + 50;
    int height = rand() % 50 + 50;
    int x = rand() % WINDOW_WIDTH;
    int y = rand() % WINDOW_HEIGHT;

    // Draw the rectangle
    printf("rectangle %d %d %d %d\n", x, y, width, height);
}

// Function to draw a colorful gradient
void drawGradient() {
    // Define the colors and their corresponding positions
    int colors[] = {
        rand() % 255,
        rand() % 255,
        rand() % 255,
        rand() % 255
    };
    int positions[] = {
        0,
        50,
        100,
        150
    };

    // Draw the gradient
    for (int i = 0; i < sizeof(colors) / sizeof(colors[0]); i++) {
        int x = positions[i] * WINDOW_WIDTH / 100;
        int y = i * WINDOW_HEIGHT / 100;
        printf("line %d %d %d %d\n", x, y, x + 5, y + 5);
    }
}

int main() {
    // Initialize the graphics window
    printf("initgraph\n");

    // Set the window title and size
    printf("title 'My Graphics Program'\n");
    printf("size %d %d\n", WINDOW_WIDTH, WINDOW_HEIGHT);

    // Draw some points, lines, and shapes
    Point p1 = {10, 20};
    Point p2 = {30, 40};
    Point p3 = {50, 60};
    drawPoint(p1);
    drawPoint(p2);
    drawPoint(p3);

    Point start = {10, 20};
    Point end = {30, 40};
    drawLine(start, end);

    drawRectangle();

    drawGradient();

    // Close the graphics window
    printf("closegraph\n");

    return 0;
}