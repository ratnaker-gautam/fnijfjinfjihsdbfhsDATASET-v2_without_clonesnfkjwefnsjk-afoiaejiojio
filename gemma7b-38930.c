//Gemma-7B DATASET v1.0 Category: QR code generator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SIZE 256

typedef struct Pixel {
    int x;
    int y;
    int color;
} Pixel;

Pixel pixels[MAX_SIZE];

void generateQR(char *data) {
    int size = (int) sqrt(strlen(data) * 2);
    int i, j, k = 0;

    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            pixels[k].x = i;
            pixels[k].y = j;
            pixels[k].color = 0;
            k++;
        }
    }

    for (i = 0; data[i] != '\0'; i++) {
        switch (data[i]) {
            case '0':
                pixels[pixels[k].x].color = 1;
                break;
            case '1':
                pixels[pixels[k].x].color = 2;
                break;
            case '2':
                pixels[pixels[k].x].color = 3;
                break;
            case '3':
                pixels[pixels[k].x].color = 4;
                break;
            case '4':
                pixels[pixels[k].x].color = 5;
                break;
            case '5':
                pixels[pixels[k].x].color = 6;
                break;
            case '6':
                pixels[pixels[k].x].color = 7;
                break;
            case '7':
                pixels[pixels[k].x].color = 8;
                break;
            case '8':
                pixels[pixels[k].x].color = 9;
                break;
            case '9':
                pixels[pixels[k].x].color = 10;
                break;
            default:
                pixels[pixels[k].x].color = 0;
                break;
        }
        k++;
    }

    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            printf("%c ", pixels[i * size + j].color);
        }
        printf("\n");
    }
}

int main() {
    char data[] = "HELLO WORLD!";
    generateQR(data);
    return 0;
}