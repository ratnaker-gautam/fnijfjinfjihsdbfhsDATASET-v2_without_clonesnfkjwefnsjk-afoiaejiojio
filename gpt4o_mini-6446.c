//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

// Define characters to draw pixel art
#define EMPTY ' '
#define PIXEL '@'

// Function to initialize the pixel art canvas
void initialize_canvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = EMPTY;
        }
    }
}

// Function to draw a smiley face
void draw_smiley_face(char canvas[HEIGHT][WIDTH]) {
    // Draw face
    for (int i = 3; i <= 7; i++) {
        for (int j = 1; j <= 18; j++) {
            if (i == 5 || i == 6) {
                if (j == 3 || j == 15) {
                    canvas[i][j] = EMPTY; // Eyes
                } else {
                    canvas[i][j] = PIXEL; // Face outline
                }
            } else {
                if (i < 5) {
                    canvas[i][j] = PIXEL; // Top part of the face
                } else {
                    if (i == 7 && j >= 6 && j <= 13) {
                        canvas[i][j] = PIXEL; // Mouth
                    } else {
                        canvas[i][j] = PIXEL; // Bottom part of the face
                    }
                }
            }
        }
    }
}

// Function to display the canvas
void display_canvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", canvas[i][j]);
        }
        printf("\n");
    }
}

// Function to introduce randomness to the pixel art
void add_randomness(char canvas[HEIGHT][WIDTH]) {
    srand(time(NULL)); // Seed the random number generator
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (canvas[i][j] == PIXEL && rand() % 5 == 0) {
                canvas[i][j] = EMPTY; // Introduce randomness by randomly turning some pixels off
            }
        }
    }
}

int main() {
    char canvas[HEIGHT][WIDTH];
    initialize_canvas(canvas);  // Initialize the canvas
    draw_smiley_face(canvas);    // Draw the smiley face
    add_randomness(canvas);       // Add random effects
    display_canvas(canvas);       // Display the generated pixel art

    return 0;
}