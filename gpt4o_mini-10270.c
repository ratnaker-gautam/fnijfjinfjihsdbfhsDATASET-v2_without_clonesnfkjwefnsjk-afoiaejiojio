//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>

#define MAX_WIDTH 40
#define MAX_HEIGHT 20

void initializeCanvas(char canvas[MAX_HEIGHT][MAX_WIDTH]) {
    for (int i = 0; i < MAX_HEIGHT; i++) {
        for (int j = 0; j < MAX_WIDTH; j++) {
            canvas[i][j] = ' ';
        }
    }
}

void displayCanvas(char canvas[MAX_HEIGHT][MAX_WIDTH]) {
    printf("\n");
    for (int i = 0; i < MAX_HEIGHT; i++) {
        for (int j = 0; j < MAX_WIDTH; j++) {
            printf("%c", canvas[i][j]);
        }
        printf("\n");
    }
}

void paintPixel(char canvas[MAX_HEIGHT][MAX_WIDTH], int x, int y, char color) {
    if (x >= 0 && x < MAX_WIDTH && y >= 0 && y < MAX_HEIGHT) {
        canvas[y][x] = color;
    } else {
        printf("Coordinates out of bounds! (%d, %d)\n", x, y);
    }
}

void paintLine(char canvas[MAX_HEIGHT][MAX_WIDTH], int x1, int y1, int x2, int y2, char color) {
    int dx = abs(x2 - x1), dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;

    while (1) {
        paintPixel(canvas, x1, y1, color);
        if (x1 == x2 && y1 == y2) break;
        int err2 = err * 2;
        if (err2 > -dy) {
            err -= dy;
            x1 += sx;
        }
        if (err2 < dx) {
            err += dx;
            y1 += sy;
        }
    }
}

int main() {
    char canvas[MAX_HEIGHT][MAX_WIDTH];
    initializeCanvas(canvas);
    
    int running = 1;
    while (running) {
        displayCanvas(canvas);
        int option;
        printf("\n*** Pixel Art Generator ***\n");
        printf("1. Paint Pixel\n");
        printf("2. Paint Line\n");
        printf("3. Clear Canvas\n");
        printf("4. Exit\n");
        printf("Select an option: ");
        scanf("%d", &option);

        switch (option) {
            case 1: {
                int x, y;
                char color;
                printf("Enter coordinates (x y): ");
                scanf("%d %d", &x, &y);
                printf("Enter color character: ");
                scanf(" %c", &color); // Note the space before %c to consume newline
                paintPixel(canvas, x, y, color);
                break;
            }
            case 2: {
                int x1, y1, x2, y2;
                char color;
                printf("Enter start coordinates (x1 y1): ");
                scanf("%d %d", &x1, &y1);
                printf("Enter end coordinates (x2 y2): ");
                scanf("%d %d", &x2, &y2);
                printf("Enter color character: ");
                scanf(" %c", &color);
                paintLine(canvas, x1, y1, x2, y2, color);
                break;
            }
            case 3:
                initializeCanvas(canvas);
                break;
            case 4:
                running = 0;
                break;
            default:
                printf("Invalid option! Please try again.\n");
        }
    }

    printf("Thank you for using the Pixel Art Generator!\n");
    return 0;
}