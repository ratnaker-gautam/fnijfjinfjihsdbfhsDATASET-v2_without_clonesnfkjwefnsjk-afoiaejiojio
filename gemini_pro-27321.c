//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 8
#define HEIGHT 8

typedef struct {
    unsigned char data[WIDTH * HEIGHT / 8];
} bitmap;

bitmap bitmap_new() {
    bitmap bmp;
    for (int i = 0; i < WIDTH * HEIGHT / 8; i++) {
        bmp.data[i] = 0;
    }
    return bmp;
}

void bitmap_set_pixel(bitmap *bmp, int x, int y) {
    int byte_index = (y * WIDTH + x) / 8;
    int bit_index = (y * WIDTH + x) % 8;
    bmp->data[byte_index] |= (1 << bit_index);
}

void bitmap_clear_pixel(bitmap *bmp, int x, int y) {
    int byte_index = (y * WIDTH + x) / 8;
    int bit_index = (y * WIDTH + x) % 8;
    bmp->data[byte_index] &= ~(1 << bit_index);
}

int bitmap_get_pixel(bitmap *bmp, int x, int y) {
    int byte_index = (y * WIDTH + x) / 8;
    int bit_index = (y * WIDTH + x) % 8;
    return (bmp->data[byte_index] >> bit_index) & 1;
}

void bitmap_print(bitmap *bmp) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%d ", bitmap_get_pixel(bmp, x, y));
        }
        printf("\n");
    }
}

int main() {
    bitmap bmp = bitmap_new();

    // Draw a line from (0, 0) to (7, 7)
    for (int i = 0; i < WIDTH; i++) {
        bitmap_set_pixel(&bmp, i, i);
    }

    // Draw a circle with radius 3 at (3, 3)
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if ((x - 3) * (x - 3) + (y - 3) * (y - 3) <= 3 * 3) {
                bitmap_set_pixel(&bmp, x, y);
            }
        }
    }

    // Print the bitmap
    bitmap_print(&bmp);

    return 0;
}