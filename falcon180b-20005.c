//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define MAX_PIXELS 1000000

int main() {
    srand(time(NULL));

    int pixels[MAX_PIXELS];
    int num_pixels = 0;

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int x = rand() % WIDTH;
            int y = rand() % HEIGHT;

            if (num_pixels >= MAX_PIXELS) {
                break;
            }

            int color = rand() % 7;

            switch (color) {
                case 0:
                    pixels[num_pixels++] = 0x000000;
                    break;
                case 1:
                    pixels[num_pixels++] = 0xFF0000;
                    break;
                case 2:
                    pixels[num_pixels++] = 0x00FF00;
                    break;
                case 3:
                    pixels[num_pixels++] = 0xFFFF00;
                    break;
                case 4:
                    pixels[num_pixels++] = 0x0000FF;
                    break;
                case 5:
                    pixels[num_pixels++] = 0xFF00FF;
                    break;
                case 6:
                    pixels[num_pixels++] = 0xFFFFFF;
                    break;
            }
        }
    }

    FILE *fp = fopen("pixel_art.bmp", "wb");

    if (!fp) {
        printf("Error: Could not create file.\n");
        exit(1);
    }

    fwrite(&num_pixels, sizeof(int), 1, fp);
    fwrite(pixels, sizeof(int), num_pixels, fp);

    fclose(fp);

    printf("Pixel art generated successfully!\n");

    return 0;
}