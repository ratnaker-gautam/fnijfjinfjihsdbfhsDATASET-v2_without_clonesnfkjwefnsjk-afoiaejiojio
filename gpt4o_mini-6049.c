//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 25

void initCanvas(char canvas[MAX_HEIGHT][MAX_WIDTH + 1]) {
    for (int i = 0; i < MAX_HEIGHT; i++) {
        for (int j = 0; j < MAX_WIDTH; j++) {
            canvas[i][j] = ' ';
        }
        canvas[i][MAX_WIDTH] = '\0'; // Null terminate for print compatibility
    }
}

void printCanvas(char canvas[MAX_HEIGHT][MAX_WIDTH + 1]) {
    for (int i = 0; i < MAX_HEIGHT; i++) {
        printf("%s\n", canvas[i]);
    }
}

void drawLine(char canvas[MAX_HEIGHT][MAX_WIDTH + 1], int x1, int y1, int x2, int y2, char symbol) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;

    while (1) {
        if (x1 >= 0 && x1 < MAX_WIDTH && y1 >= 0 && y1 < MAX_HEIGHT) {
            canvas[y1][x1] = symbol;
        }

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

void drawText(char canvas[MAX_HEIGHT][MAX_WIDTH + 1], const char* text, int x, int y) {
    int len = strlen(text);
    for (int i = 0; i < len; i++) {
        if (x + i < MAX_WIDTH && y < MAX_HEIGHT) {
            canvas[y][x + i] = text[i];
        }
    }
}

void drawBorder(char canvas[MAX_HEIGHT][MAX_WIDTH + 1]) {
    for (int i = 0; i < MAX_WIDTH; i++) {
        canvas[0][i] = '#';
        canvas[MAX_HEIGHT - 1][i] = '#';
    }
    for (int i = 0; i < MAX_HEIGHT; i++) {
        canvas[i][0] = '#';
        canvas[i][MAX_WIDTH - 1] = '#';
    }
}

int main() {
    char canvas[MAX_HEIGHT][MAX_WIDTH + 1];
    initCanvas(canvas);

    // Draw canvas border
    drawBorder(canvas);
    
    // Draw some ASCII art elements
    drawLine(canvas, 10, 5, 70, 5, '-'); // Horizontal line
    drawLine(canvas, 10, 6, 10, 15, '|'); // Vertical line
    drawLine(canvas, 70, 6, 70, 15, '|'); // Vertical line
    drawLine(canvas, 10, 15, 70, 15, '-'); // Bottom line

    // Draw Text
    drawText(canvas, "Welcome to the ASCII Art Generator!", 12, 7);
    drawText(canvas, "Type your text below and enjoy!", 20, 9);
    drawText(canvas, "Press ENTER to create ASCII art.", 15, 11);

    // Printing the canvas
    printCanvas(canvas);

    // Simple interaction from user
    char input[100];
    printf("\nEnter text: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove the newline at the end

    // Clear previous area and draw new text
    memset(canvas[11], ' ', MAX_WIDTH); // Clear the line
    drawText(canvas, input, 18, 11); // Draw the new text

    // Print the updated canvas
    printCanvas(canvas);

    return 0;
}