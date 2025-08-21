//MISTRAL-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define WIDTH 31
#define HEIGHT 11

void image_to_ascii(unsigned char img[WIDTH][HEIGHT], char ascii[WIDTH][HEIGHT]) {
    int i, j, intensity;
    char ch;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            intensity = img[j][i];
            if (intensity > 200)
                ch = '*';
            else if (intensity > 150)
                ch = 'o';
            else if (intensity > 100)
                ch = 'x';
            else if (intensity > 50)
                ch = '+';
            else
                ch = ' ';
            ascii[j][i] = ch;
        }
    }
}

void display_ascii_art(char ascii[WIDTH][HEIGHT]) {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++)
            printf("%c", ascii[j][i]);
        printf("\n");
    }
}

int main() {
    unsigned char image[WIDTH][HEIGHT];
    char ascii_art[WIDTH][HEIGHT];

    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (i < 2 || i >= HEIGHT - 2 || j < 2 || j >= WIDTH - 2)
                image[j][i] = 0;
            else {
                image[j][i] = (j + i) % 2 == 0 ? 255 : 0;
            }
        }
    }

    image_to_ascii(image, ascii_art);
    display_ascii_art(ascii_art);

    return 0;
}