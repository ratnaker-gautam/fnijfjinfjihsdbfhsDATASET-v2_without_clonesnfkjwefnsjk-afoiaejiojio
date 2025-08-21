//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 10

void initializeCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = ' '; // Initialize to empty space
        }
    }
}

void printCanvas(char canvas[HEIGHT][WIDTH]) {
    printf("\n");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", canvas[y][x]);
        }
        printf("\n");
    }
    printf("\n");
}

void drawPixel(char canvas[HEIGHT][WIDTH], int x, int y, char color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = color;
    } else {
        printf("Pixel out of bounds\n");
    }
}

void clearCanvas(char canvas[HEIGHT][WIDTH]) {
    initializeCanvas(canvas);
}

int main() {
    char canvas[HEIGHT][WIDTH];
    initializeCanvas(canvas);

    char command[10];
    int x, y;
    char color;

    while (1) {
        printCanvas(canvas);
        printf("Enter command (draw x y color / clear / exit): ");
        fgets(command, sizeof(command), stdin);

        if (strncmp(command, "draw", 4) == 0) {
            if (sscanf(command + 5, "%d %d %c", &x, &y, &color) == 3) {
                drawPixel(canvas, x, y, color);
            } else {
                printf("Invalid draw command format. Use: draw x y color\n");
            }
        } else if (strncmp(command, "clear", 5) == 0) {
            clearCanvas(canvas);
        } else if (strncmp(command, "exit", 4) == 0) {
            break;
        } else {
            printf("Invalid command. Use: draw, clear, or exit\n");
        }
    }

    printf("Exiting pixel art generator. Bye!\n");
    return 0;
}