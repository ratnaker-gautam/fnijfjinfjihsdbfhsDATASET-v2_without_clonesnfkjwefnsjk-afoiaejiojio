//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 640
#define HEIGHT 480
#define PIXEL_SIZE 4
#define IMAGE_SIZE (WIDTH * HEIGHT * PIXEL_SIZE)

unsigned char image[IMAGE_SIZE];

void generate_image() {
    int i, j, k;
    srand(time(0));

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int color = rand() % 16;

            for (k = 0; k < PIXEL_SIZE; k++) {
                int x = j * PIXEL_SIZE + k;
                int y = i * PIXEL_SIZE + k;

                if (color & (1 << k)) {
                    image[y * WIDTH * PIXEL_SIZE + x] = 0xff;
                } else {
                    image[y * WIDTH * PIXEL_SIZE + x] = 0x00;
                }
            }
        }
    }
}

void save_image(const char* filename) {
    FILE* file = fopen(filename, "wb");

    if (file == NULL) {
        printf("Error: Could not open file '%s'\n", filename);
        exit(1);
    }

    fwrite(image, IMAGE_SIZE, 1, file);

    fclose(file);
}

int main() {
    generate_image();
    save_image("image.bmp");

    return 0;
}