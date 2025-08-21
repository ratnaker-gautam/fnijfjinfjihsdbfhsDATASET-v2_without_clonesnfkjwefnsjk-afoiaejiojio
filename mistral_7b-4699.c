//MISTRAL-7B DATASET v1.0 Category: Digital Watermarking ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WATERMARK "WATERMARK"
#define WATERMARK_LENGTH 7
#define WIDTH 5
#define HEIGHT 5

typedef struct {
    int data[WIDTH][HEIGHT];
} image;

image create_image() {
    image img;
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            img.data[i][j] = rand() % 256;
        }
    }

    return img;
}

void embed_watermark(image* img, char* watermark) {
    int i, j, watermark_index = 0;
    float emb_strength = 1.0;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (img->data[i][j] < 128) {
                img->data[i][j] += (emb_strength * ((watermark[watermark_index] - 48)));
                watermark_index++;
                if (watermark_index >= WATERMARK_LENGTH) {
                    watermark_index = 0;
                }
            }
        }
    }
}

void print_image(image img) {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%d ", img.data[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    image original_image = create_image();
    char watermark[] = WATERMARK;

    printf("Original Image:\n");
    print_image(original_image);

    embed_watermark(&original_image, watermark);

    printf("\nWatermarked Image:\n");
    print_image(original_image);

    return 0;
}