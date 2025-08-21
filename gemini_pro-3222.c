//GEMINI-pro DATASET v1.0 Category: QR code reader ; Style: Cyberpunk
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 21
#define HEIGHT 21

char grid[HEIGHT][WIDTH];

// Cyberpunk-style ASCII art for QR code grid
const char *ascii_grid =
    "████████████████████████████████████████████████████████████████████\n"
    "█████▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒█████\n"
    "█████▒▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒█████\n"
    "█████▒▒▓▓▓▒▒▒▒▒▓▓▓▓▓▓▓▓▓▓▒▒▒▒▒▒▒▒█▓▓▓▓▓▓█▒▒▒▒▒▒▒▒▒▓▓▒▒▓▓▓▓▓▒▒▓▓█████\n"
    "█████▒▒▒▓▒▒▒▒▓▒▒▒▓▒▒▒▒▒▒▒▒▒▒▒▒▒▒│▒█▒▒▒▒█▓▒▒▒▒▒▒▒▒▓▒▓▒▒▒▒▒▒▒▒▒▒▒█████\n"
    "█████▒▒▒▓▓▒▒▓▒▓▒▒▒▓▒▓▒▒▓▒▒▒▒▒▒▒│░█▓▒▒▒▒█▒▒▒▒▒▓▓▓▒▒▓▓▒▒▓▒▒▓▓▒▓▓█████\n"
    "█████▒▒▓▒▒▒▓▒▒▓▒▓▒▓▒▓▒▒▒▒▒▒▒▒▒▒│▒█▒▒▓▒▒█▓▒▓▓▓▓▓▒▒▒▓▒▓▓▓▓▓▒▒▒▓▒▒█████\n"
    "█████▒▒▓▒▓▓▒▒▓▒▓▓▓▒▓▒▓▒▓▒▒▒▒▒▒▒│▒█▓▓▒▓▓▓▒▓▒▓▓▓▓▓▒▒▒▒▒▒▓▓▓▓▓▓▒▓▓█████\n"
    "█████▒▒▓▒▓▒▓▒▒▒▓▒▒▒▒▓▒▓▒▒▒▒▒▒▒▒│▒█▓▓▒▒▓▒▓▒▒▓▒▓▒▓▒▓▓▓▓▒▒▓▒▒▒▒▒▓▓▓▓█████\n"
    "█████▒▒▒▒▒▓▒▒▒▒▒▒▓▒▒▒▓▒▒▒▒▒▒▒▒▒ │█▓▒▓▒▓▓▒▒▓▓▒▓▓▓▒▓▒▓▒▒▒▒▒▓▓▓▓▓▒▓▒▒█████\n"
    "█████▒▒▒▒▒▒▓▒▓▒▓▒▒▓▒▒▓▒▓▒▒▒▒▒▒▒▒▒│▒█▓▓▒▓▓▒▓▓▓▒▒▒▒▓▓▒▓▒▒▒▒▒▒▓▒▓▓▓▓▒█████\n"
    "█████▒▒▒▒▒▒▒▒▒▒▒▒▓▒▒▒▓▓▒▒▒▒▒▒▒▒▒▒▒▒│░▒▓▓▒▓▓▓▒▓▒▒▓▒▒▒▓▒▒▒▒▒▒▒▒▒▒▒▒▒▓█████\n"
    "█████▒▒▒▓▓▒▒▒▒▒▒▒▒▒▓▒▒░░░▒▒▒▒▒▒▒▒▒▒▒▒│▒▓▓▓▒▓▒▒▓▒▒▓▒▓▒▒▒▒▒▒▒▒▒▒▒▒▓▓▓▓█████\n"
    "█████▒▒▓▓▒▒▒▓▒▒▓▒▓▒▒▓▒▒▒░░░░░░░░░░░░░░▒▓▒▓▓▒▒▓▓▓▒▒▒▓▓▒▒▒▒▒▒▒▓▒▒▒▓▓▒▒█████\n"
    "█████▒▒▓▓▒▓▒▒▒▒▒▓░░▒▒▒▒▓▒▒▒░░░░░░░░░░░░░▒▒▓▓▓▒▒▓▓▓▒▒▒▒▓▓▒▒▓▒▒▓▒▒▒▓▒▓▓▓█████\n"
    "█████▒▒▓▒▓▒▒▒▓▒▒▒▒▒▓▓▒▒▓▓▒▒▒▒▒░░░░░░░░░░░░▒▓▓▒▒▓▓▒▓▓▒▓▓▒▒▓▒▒▒▒▒▓▒▓▒▓▓▓▓█████\n"
    "█████▒▒▓▒▒▒▒▒▒▒▒▒▒▒▒▒▒▓▓▓▒▒▓▒▒▒▒▒▒░░░░░░▒▒▓▓▓▒▒▒▒▓▒▓▓▒▒▒▒▒▒▒▓▒▓▓▓▒▓▓▓▓▓▓▓█████\n"
    "█████▒▒▒▒▒▒▒▒▓▒▒▒▒▒▒▒▒▒▒▒▒▓▓▓▒▒▒▒▒▒▒▒░░▒▒▒▒▒▒▓▒▓▒▒▓▓▒▓▓▓▓▓▓▒▓▓▓▒▓▒▓▓▒▒▓█████\n"
    "█████▒▒▒▒▓▓▒▒▒▓▓████████▓▓▒▒▒▓▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▓▓▒▓▓▓▓▒▓▒▒▓▓▓▓▒▓▒▓▒▓█████\n"
    "█████▒▒▒▒▓▓▒▒▒▒▒▓▓▓▓▓▓▓▒▓▓▒▒▓▒▒▒▒▒▒▒▒▒▒▒▒▒▓▓▒▓▒▓▓▓▓▒▓▓▓▓▓▒▓▓▓▓▓▓▓▓▒▒█████\n"
    "████████████████████████████████████████████████████████████████████████";

typedef struct {
    int x;
    int y;
} Point;

bool is_valid_point(Point point) {
    return point.x >= 0 && point.x < WIDTH && point.y >= 0 && point.y < HEIGHT;
}

void print_grid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", grid[y][x]);
        }
        printf("\n");
    }
}

int main() {
    // Load the QR code grid from the ASCII art
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = ascii_grid[y * WIDTH + x];
        }
    }

    // Set the starting point for the QR code reader
    Point start = {10, 10};

    // The main loop for reading the QR code
    while (true) {
        // Get the current position and value
        char value = grid[start.y][start.x];

        // Check if we have reached the end of the QR code
        if (value == '▓') {
            printf("QR code successfully read!\n");
            break;
        }

        // Move the starting point based on the current value
        switch (value) {
            case '▒':
                start.x++;
                break;
            case '░':
                start.y++;
                break;
            case '█':
                start.x--;
                break;
            case '│':
                start.y--;
                break;
        }

        // Check if the new position is valid
        if (!is_valid_point(start)) {
            printf("Invalid QR code!\n");
            break;
        }
    }

    print_grid();

    return 0;
}