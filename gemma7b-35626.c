//Gemma-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Pixel {
    int r, g, b, a;
} Pixel;

Pixel pixels[1024];

void convertImageToASCII(Pixel *pixels, int width, int height) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int average = (pixels[x + width * y].r + pixels[x + width * y].g + pixels[x + width * y].b) / 3;
            switch (average) {
                case 0:
                    printf(" ");
                    break;
                case 1:
                    printf(".");
                    break;
                case 2:
                    printf(",");
                    break;
                case 3:
                    printf("*");
                    break;
                case 4:
                    printf("$");
                    break;
                default:
                    printf("%c", average + 48);
                    break;
            }
        }
        printf("\n");
    }
}

int main() {
    // Initialize the pixels array
    for (int i = 0; i < 1024; i++) {
        pixels[i].r = pixels[i].g = pixels[i].b = pixels[i].a = 0;
    }

    // Convert the image to ASCII art
    convertImageToASCII(pixels, 8, 8);

    return 0;
}