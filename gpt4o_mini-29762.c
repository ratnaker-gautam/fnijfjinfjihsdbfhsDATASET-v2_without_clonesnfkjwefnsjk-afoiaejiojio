//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 16
#define HEIGHT 16

// Define some colors
#define COLOR_BLACK   "  "
#define COLOR_WHITE   "⚪"
#define COLOR_RED     "🔴"
#define COLOR_GREEN   "🟢"
#define COLOR_BLUE    "🔵"
#define COLOR_YELLOW  "🟡"
#define COLOR_PURPLE  "🟣"
#define COLOR_CYAN    "🔵"
#define COLOR_GRAY    "⚫"

// A structure to define a pixel
typedef struct {
    char *symbol;
} Pixel;

// A structure to define the canvas
typedef struct {
    Pixel canvas[HEIGHT][WIDTH];
} Canvas;

// Function to initialize the canvas with a default color
void initializeCanvas(Canvas *canvas) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            canvas->canvas[y][x].symbol = COLOR_BLACK; // Default color is black
        }
    }
}

// Function to set a pixel to a specific color
void setPixel(Canvas *canvas, int x, int y, char *color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas->canvas[y][x].symbol = color;
    }
}

// Function to display the canvas
void displayCanvas(Canvas *canvas) {
    system("clear"); // Clear the terminal
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            printf("%s", canvas->canvas[y][x].symbol);
        }
        printf("\n");
    }
}

// Main function
int main() {
    Canvas canvas;
    initializeCanvas(&canvas);

    // Create a checkerboard pattern
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            if ((x + y) % 2 == 0) {
                setPixel(&canvas, x, y, COLOR_WHITE);
            } else {
                setPixel(&canvas, x, y, COLOR_BLACK);
            }
        }
    }
    
    // Display the checkerboard
    displayCanvas(&canvas);
    getchar(); // Wait for user input

    // Add a colorful heart
    // Coordinates for the heart
    int heart[5][5] = {
        {1, 1, 0, 1, 1},
        {1, 1, 1, 1, 0},
        {0, 1, 1, 1, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 0, 0, 0}
    };
    
    // Set heart pixels in the middle of the canvas
    int heart_x_offset = 6;
    int heart_y_offset = 6;

    for (int y = 0; y < 5; ++y) {
        for (int x = 0; x < 5; ++x) {
            if (heart[y][x]) {
                setPixel(&canvas, heart_x_offset + x, heart_y_offset + y, COLOR_RED);
            }
        }
    }

    // Display the canvas with heart
    displayCanvas(&canvas);
    getchar(); // Wait for user input

    // Draw an outline of a blue square
    int square_x_offset = 2;
    int square_y_offset = 2;

    for (int y = 0; y < 4; ++y) {
        for (int x = 0; x < 4; ++x) {
            if (y == 0 || y == 3 || x == 0 || x == 3) {
                setPixel(&canvas, square_x_offset + x, square_y_offset + y, COLOR_BLUE);
            }
        }
    }

    // Display the canvas with the square
    displayCanvas(&canvas);
    getchar(); // Wait for user input

    // Fill a green rectangle
    int rect_x_offset = 12;
    int rect_y_offset = 8;
    
    for (int y = 0; y < 4; ++y) {
        for (int x = 0; x < 8; ++x) {
            setPixel(&canvas, rect_x_offset + x, rect_y_offset + y, COLOR_GREEN);
        }
    }

    // Display the final canvas
    displayCanvas(&canvas);
    getchar(); // Wait for user input to exit

    return 0;
}