//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_SHAPES 10

void initCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = ' ';
        }
    }
}

void printCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(canvas[i][j]);
        }
        putchar('\n');
    }
}

void drawLine(char canvas[HEIGHT][WIDTH], int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;

    while (1) {
        if (x1 >= 0 && x1 < WIDTH && y1 >= 0 && y1 < HEIGHT) {
            canvas[y1][x1] = '#';
        }
        if (x1 == x2 && y1 == y2) break;
        int err2 = err * 2;
        if (err2 > -dy) { err -= dy; x1 += sx; }
        if (err2 < dx) { err += dx; y1 += sy; }
    }
}

void drawRectangle(char canvas[HEIGHT][WIDTH], int x, int y, int w, int h) {
    drawLine(canvas, x, y, x + w - 1, y);
    drawLine(canvas, x, y, x, y + h - 1);
    drawLine(canvas, x + w - 1, y, x + w - 1, y + h - 1);
    drawLine(canvas, x, y + h - 1, x + w - 1, y + h - 1);
}

void drawCircle(char canvas[HEIGHT][WIDTH], int xc, int yc, int r) {
    int x = r, y = 0;
    int err = 1 - x;

    while (x >= y) {
        int coords[8][2] = {
            {xc + x, yc + y}, {xc + y, yc + x},
            {xc - y, yc + x}, {xc - x, yc + y},
            {xc - x, yc - y}, {xc - y, yc - x},
            {xc + y, yc - x}, {xc + x, yc - y}
        };
        for (int i = 0; i < 8; i++) {
            if(coords[i][0] >= 0 && coords[i][0] < WIDTH && coords[i][1] >= 0 && coords[i][1] < HEIGHT) {
                canvas[coords[i][1]][coords[i][0]] = '#';
            }
        }
        if (err <= 0) {
            y++;
            err += 2 * y + 1;
        }
        if (err > 0) {
            x--;
            err -= 2 * x + 1;
        }
    }
}

int main() {
    char canvas[HEIGHT][WIDTH];
    initCanvas(canvas);

    printf("Welcome to the Pixel Art Generator!\n");
    printf("You can create the following shapes:\n");
    printf("1. Line (x1, y1, x2, y2)\n");
    printf("2. Rectangle (x, y, width, height)\n");
    printf("3. Circle (x_center, y_center, radius)\n");
    
    int choice;
    while (1) {
        printf("\nChoose a shape to draw (1-3) or 0 to exit: ");
        scanf("%d", &choice);
        if (choice == 0) break;

        if (choice == 1) {
            int x1, y1, x2, y2;
            printf("Enter coordinates x1, y1, x2, y2: ");
            scanf("%d %d %d %d", &x1, &y1, &x2, &y2);
            drawLine(canvas, x1, y1, x2, y2);
        } else if (choice == 2) {
            int x, y, w, h;
            printf("Enter x, y, width, height: ");
            scanf("%d %d %d %d", &x, &y, &w, &h);
            drawRectangle(canvas, x, y, w, h);
        } else if (choice == 3) {
            int xc, yc, r;
            printf("Enter center x, y and radius: ");
            scanf("%d %d %d", &xc, &yc, &r);
            drawCircle(canvas, xc, yc, r);
        } else {
            printf("Invalid choice! Please enter a number between 1 and 3.\n");
            continue;
        }
        
        printCanvas(canvas);
        initCanvas(canvas);  // Reset canvas after drawing
    }

    printf("Thank you for using the Pixel Art Generator!\n");
    return 0;
}