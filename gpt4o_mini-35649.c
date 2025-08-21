//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 10

void initializeCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = ' ';
        }
    }
}

void drawPixel(char canvas[HEIGHT][WIDTH], int x, int y, char symbol) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = symbol;
    }
}

void displayCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(canvas[i][j]);
        }
        putchar('\n');
    }
}

void drawBalcony(char canvas[HEIGHT][WIDTH]) {
    for (int x = 2; x < 18; x++) {
        drawPixel(canvas, x, 7, '-');
    }
    for (int x = 5; x <= 15; x += 4) {
        drawPixel(canvas, x, 6, '|');
    }
}

void drawJuliet(char canvas[HEIGHT][WIDTH]) {
    drawPixel(canvas, 10, 5, 'J'); // Representing Juliet
}

void drawRomeo(char canvas[HEIGHT][WIDTH]) {
    drawPixel(canvas, 8, 8, 'R'); // Representing Romeo
}

void drawHeart(char canvas[HEIGHT][WIDTH]) {
    drawPixel(canvas, 4, 3, '<');
    drawPixel(canvas, 5, 3, '3');
    drawPixel(canvas, 6, 3, '>');
    drawPixel(canvas, 3, 4, '<');
    drawPixel(canvas, 6, 4, '>');
    drawPixel(canvas, 4, 5, '<');
    drawPixel(canvas, 5, 5, '3');
    drawPixel(canvas, 6, 5, '>');
}

int main() {
    char canvas[HEIGHT][WIDTH];

    initializeCanvas(canvas);
    
    drawBalcony(canvas);
    drawJuliet(canvas);
    drawRomeo(canvas);
    drawHeart(canvas);

    printf("~~~ The Balcony Scene ~~~\n");
    printf("   ~ Romeo & Juliet ~   \n");
    printf("\n");
    displayCanvas(canvas);
    
    printf("\nEnter your wish (e.g., 'more love', 'another scene', etc.): ");
    char wish[50];
    fgets(wish, sizeof(wish), stdin);
    wish[strcspn(wish, "\n")] = 0; // Remove newline character
    
    printf("\nYour wish is: \"%s\"\n", wish);
    if (strstr(wish, "love")) {
        printf("Love is indeed blooming in Verona!\n");
    } else {
        printf("Ah, my dear, wishes make the heart grow fonder!\n");
    }
    
    return 0;
}