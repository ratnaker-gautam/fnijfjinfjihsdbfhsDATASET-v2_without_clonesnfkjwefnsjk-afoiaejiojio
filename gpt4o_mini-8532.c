//GPT-4o-mini DATASET v1.0 Category: Recursive ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototype
void drawSierpinski(int order, int height, int width, char **canvas, int x, int y);
void printCanvas(int height, int width, char **canvas);
char **createCanvas(int height, int width);
void freeCanvas(char **canvas, int height);

int main() {
    int order;

    // Get the order of the Sierpinski Triangle from the user
    printf("Enter the order of the Sierpinski Triangle (0-6): ");
    scanf("%d", &order);

    if(order < 0 || order > 6) {
        printf("Order must be between 0 and 6.\n");
        return 1;
    }

    // Calculate the height and width of the canvas based on the order
    int height = pow(2, order);
    int width = height * 2 - 1;

    // Create a canvas to draw the triangle
    char **canvas = createCanvas(height, width);

    // Draw the Sierpinski Triangle recursively
    drawSierpinski(order, height, width, canvas, 0, width / 2);

    // Print the resulting canvas
    printCanvas(height, width, canvas);

    // Free the allocated canvas memory
    freeCanvas(canvas, height);

    return 0;
}

// Function to create a canvas filled with spaces
char **createCanvas(int height, int width) {
    char **canvas = (char **)malloc(height * sizeof(char *));
    for (int i = 0; i < height; i++) {
        canvas[i] = (char *)malloc(width * sizeof(char));
        for (int j = 0; j < width; j++) {
            canvas[i][j] = ' ';
        }
    }
    return canvas;
}

// Recursive function to draw the Sierpinski Triangle
void drawSierpinski(int order, int height, int width, char **canvas, int x, int y) {
    if (order == 0) {
        canvas[x][y] = '*'; // Draw a single point
    } else {
        // Draw three smaller triangles
        drawSierpinski(order - 1, height, width, canvas, x, y); // Top triangle
        drawSierpinski(order - 1, height, width, canvas, x + (1 << (order - 1)), y - (1 << (order - 1))); // Left triangle
        drawSierpinski(order - 1, height, width, canvas, x + (1 << (order - 1)), y + (1 << (order - 1))); // Right triangle
    }
}

// Function to print the canvas to the console
void printCanvas(int height, int width, char **canvas) {
    printf("\nSierpinski Triangle of Order: %d\n", height);
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%c", canvas[i][j]);
        }
        printf("\n");
    }
}

// Function to free allocated memory for the canvas
void freeCanvas(char **canvas, int height) {
    for (int i = 0; i < height; i++) {
        free(canvas[i]);
    }
    free(canvas);
}