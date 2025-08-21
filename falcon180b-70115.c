//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 512
#define HEIGHT 512
#define MAX_CHAR 256

typedef struct {
    int x, y;
} Point;

typedef struct {
    char data[WIDTH][HEIGHT];
} Image;

void init_image(Image *image) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            image->data[i][j] = rand() % MAX_CHAR;
        }
    }
}

void print_image(Image *image) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", image->data[i][j]);
        }
        printf("\n");
    }
}

void add_watermark(Image *image, char *watermark) {
    int watermark_size = strlen(watermark);
    int image_size = HEIGHT * WIDTH;
    int i, j, k;

    for (i = 0; i < watermark_size; i++) {
        for (j = 0; j < image_size; j++) {
            if (j % watermark_size == i) {
                k = j / watermark_size;
                image->data[k][j] = watermark[i];
            }
        }
    }
}

int main() {
    Image image;
    char watermark[] = "Ye Olde Watermark";

    init_image(&image);
    add_watermark(&image, watermark);

    printf("Image with watermark:\n");
    print_image(&image);

    return 0;
}