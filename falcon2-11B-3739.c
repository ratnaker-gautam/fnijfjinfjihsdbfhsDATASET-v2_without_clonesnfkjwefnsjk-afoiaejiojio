//Falcon2-11B DATASET v1.0 Category: Pixel Art Generator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int x;
    int y;
    int width;
    int height;
    int r;
    int g;
    int b;
} pixel;

void print_pixel(pixel *pixel) {
    printf("%d %d %d %d %d\n", pixel->x, pixel->y, pixel->width, pixel->height, pixel->r, pixel->g, pixel->b);
}

void generate_spaceship() {
    pixel spaceship[8];
    spaceship[0].x = 0;
    spaceship[0].y = 0;
    spaceship[0].width = 3;
    spaceship[0].height = 3;
    spaceship[0].r = 255;
    spaceship[0].g = 0;
    spaceship[0].b = 0;
    spaceship[1].x = 0;
    spaceship[1].y = 1;
    spaceship[1].width = 3;
    spaceship[1].height = 1;
    spaceship[1].r = 255;
    spaceship[1].g = 255;
    spaceship[1].b = 255;
    spaceship[2].x = 1;
    spaceship[2].y = 0;
    spaceship[2].width = 3;
    spaceship[2].height = 3;
    spaceship[2].r = 255;
    spaceship[2].g = 255;
    spaceship[2].b = 0;
    spaceship[3].x = 1;
    spaceship[3].y = 1;
    spaceship[3].width = 3;
    spaceship[3].height = 1;
    spaceship[3].r = 255;
    spaceship[3].g = 255;
    spaceship[3].b = 255;
    spaceship[4].x = 2;
    spaceship[4].y = 0;
    spaceship[4].width = 1;
    spaceship[4].height = 3;
    spaceship[4].r = 255;
    spaceship[4].g = 255;
    spaceship[4].b = 0;
    spaceship[5].x = 2;
    spaceship[5].y = 1;
    spaceship[5].width = 1;
    spaceship[5].height = 1;
    spaceship[5].r = 255;
    spaceship[5].g = 255;
    spaceship[5].b = 255;
    spaceship[6].x = 3;
    spaceship[6].y = 0;
    spaceship[6].width = 1;
    spaceship[6].height = 3;
    spaceship[6].r = 255;
    spaceship[6].g = 255;
    spaceship[6].b = 0;
    spaceship[7].x = 3;
    spaceship[7].y = 1;
    spaceship[7].width = 1;
    spaceship[7].height = 1;
    spaceship[7].r = 255;
    spaceship[7].g = 255;
    spaceship[7].b = 255;

    printf("Generating Spaceship\n");
    printf("Pixel\tX\tY\tWidth\tHeight\tR\tG\tB\n");
    for (int i = 0; i < 8; i++) {
        print_pixel(&spaceship[i]);
    }
}

int main() {
    generate_spaceship();
    return 0;
}