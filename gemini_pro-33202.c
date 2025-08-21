//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: retro
// Journey to the center of the monochrome matrix

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// 8-bit grayscale pixel
typedef unsigned char pixel_t;

// Matrix dimensions
#define MATRIX_WIDTH  128
#define MATRIX_HEIGHT 128

// Luminance threshold for pixel classification
#define LUMINANCE_THRESHOLD 128

// Textual representation of grayscale level
char *grayscale_chars[] = {
    " ", ".", ",", "-", "=", "+", "*", "#", "@"
};

// Initialize the matrix with random pixel values
void init_matrix(pixel_t matrix[MATRIX_HEIGHT][MATRIX_WIDTH]) {
    srand(time(NULL));
    for (int i = 0; i < MATRIX_HEIGHT; i++) {
        for (int j = 0; j < MATRIX_WIDTH; j++) {
            matrix[i][j] = rand() % 256;
        }
    }
}

// Classify pixels into light and dark based on luminance threshold
void classify_pixels(pixel_t matrix[MATRIX_HEIGHT][MATRIX_WIDTH], int classified_matrix[MATRIX_HEIGHT][MATRIX_WIDTH]) {
    for (int i = 0; i < MATRIX_HEIGHT; i++) {
        for (int j = 0; j < MATRIX_WIDTH; j++) {
            classified_matrix[i][j] = (matrix[i][j] > LUMINANCE_THRESHOLD) ? 1 : 0;
        }
    }
}

// Find the center of the matrix by walking through pixel classifications
int find_center(int classified_matrix[MATRIX_HEIGHT][MATRIX_WIDTH]) {
    int x = MATRIX_WIDTH / 2;
    int y = MATRIX_HEIGHT / 2;
    int direction = 0; // 0: right, 1: down, 2: left, 3: up
    int step_count = 0;

    while (step_count < 1000) {
        // Move in the current direction
        switch (direction) {
            case 0:
                x++;
                break;
            case 1:
                y++;
                break;
            case 2:
                x--;
                break;
            case 3:
                y--;
                break;
        }

        // Check if we've reached the edge of the matrix
        if (x < 0 || x >= MATRIX_WIDTH || y < 0 || y >= MATRIX_HEIGHT) {
            // Wrap around to the opposite edge
            switch (direction) {
                case 0:
                    x = MATRIX_WIDTH - 1;
                    break;
                case 1:
                    y = MATRIX_HEIGHT - 1;
                    break;
                case 2:
                    x = 0;
                    break;
                case 3:
                    y = 0;
                    break;
            }
        }

        // Check if we've hit a dark pixel
        if (classified_matrix[y][x] == 0) {
            // Turn left and keep walking
            direction = (direction + 1) % 4;
            step_count++;
        }
    }

    // Return the final coordinates
    return (y << 8) | x;
}

// Visualize the matrix using ASCII characters
void visualize_matrix(pixel_t matrix[MATRIX_HEIGHT][MATRIX_WIDTH], int center_x, int center_y) {
    for (int i = 0; i < MATRIX_HEIGHT; i++) {
        for (int j = 0; j < MATRIX_WIDTH; j++) {
            // Print the ASCII character representing the grayscale level
            printf("%s", grayscale_chars[matrix[i][j] / 32]);
        }

        // Mark the center of the matrix with a special character
        if (i == center_y) {
            printf("  *  ");
        } else {
            printf("     ");
        }

        // Print a newline character
        printf("\n");
    }
}

int main() {
    // Initialize the matrix
    pixel_t matrix[MATRIX_HEIGHT][MATRIX_WIDTH];
    init_matrix(matrix);

    // Classify pixels into light and dark
    int classified_matrix[MATRIX_HEIGHT][MATRIX_WIDTH];
    classify_pixels(matrix, classified_matrix);

    // Find the center of the matrix
    int center = find_center(classified_matrix);
    int center_y = center >> 8;
    int center_x = center & 0xFF;

    // Visualize the matrix
    visualize_matrix(matrix, center_x, center_y);

    return 0;
}