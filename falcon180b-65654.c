//Falcon-180B DATASET v1.0 Category: Image Steganography ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 100
#define HEIGHT 100
#define MAX_COLOR 256

typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
} Color;

void init_image(Color* image) {
    int i, j;
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            image[i * WIDTH + j].r = i * MAX_COLOR / HEIGHT;
            image[i * WIDTH + j].g = j * MAX_COLOR / WIDTH;
            image[i * WIDTH + j].b = 0;
        }
    }
}

void hide_message(Color* image, char* message) {
    int i, j, k;
    for (i = 0; i < strlen(message); ++i) {
        for (j = 0; j < HEIGHT; ++j) {
            for (k = 0; k < WIDTH; ++k) {
                if (message[i] == '1') {
                    image[j * WIDTH + k].r += 1;
                } else if (message[i] == '0') {
                    image[j * WIDTH + k].r -= 1;
                }
            }
        }
    }
}

void save_image(Color* image, char* filename) {
    FILE* fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error: failed to open output file\n");
        exit(1);
    }

    int i, j;
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            fprintf(fp, "%d %d %d\n", image[i * WIDTH + j].r, image[i * WIDTH + j].g, image[i * WIDTH + j].b);
        }
    }

    fclose(fp);
}

int main() {
    Color image[HEIGHT * WIDTH];
    init_image(image);

    char message[] = "Hello, world!";
    hide_message(image, message);

    save_image(image, "output.txt");

    return 0;
}