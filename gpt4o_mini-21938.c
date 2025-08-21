//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define PIXEL '#'  // Character used to represent a filled pixel
#define EMPTY ' '  // Character for empty space

typedef struct {
    char pixels[HEIGHT][WIDTH];
} PixelArt;

void initializePixelArt(PixelArt *art) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            art->pixels[i][j] = EMPTY;
        }
    }
}

void setPixel(PixelArt *art, int x, int y, char value) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        art->pixels[y][x] = value;
    }
}

void clearPixelArt(PixelArt *art) {
    initializePixelArt(art);
}

void printPixelArt(const PixelArt *art) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(art->pixels[i][j]);
        }
        putchar('\n');
    }
}

void drawCharacter(PixelArt *art, int startX, int startY, const char *characterData[], int charHeight, int charWidth) {
    for (int y = 0; y < charHeight; y++) {
        for (int x = 0; x < charWidth; x++) {
            if (characterData[y][x] == PIXEL) {
                setPixel(art, startX + x, startY + y, PIXEL);
            }
        }
    }
}

void generateRandomPixelArt(PixelArt *art) {
    srand(time(NULL));
    for (int i = 0; i < 50; i++) {  // Create 50 random pixels
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        setPixel(art, x, y, PIXEL);
    }
}

int main() {
    PixelArt art;
    initializePixelArt(&art);

    const char *heart[] = {
        "  ##  ##  ", 
        "##########", 
        "##########", 
        " ######## ", 
        "  ######  ", 
        "   ####   ", 
        "    ##    ",
        "           ",
        "           ",
        "           "
    };
    
    clearPixelArt(&art);
    drawCharacter(&art, 0, 0, heart, 10, 10);
    
    printf("Pixel Art Heart:\n");
    printPixelArt(&art);

    clearPixelArt(&art);
    generateRandomPixelArt(&art);
    
    printf("\nRandom Pixel Art:\n");
    printPixelArt(&art);

    return 0;
}