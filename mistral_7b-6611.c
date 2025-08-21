//MISTRAL-7B DATASET v1.0 Category: Pixel Art Generator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <stdint.h>

#define WIDTH 32
#define HEIGHT 32

typedef unsigned char pixel;
typedef struct {
    int x, y;
} point;

pixel sun[WIDTH * HEIGHT];

void init_sun() {
    int i;

    for (i = 0; i < WIDTH * HEIGHT; i++) {
        if (i < 16 * 16 || i > 26 * 26)
            sun[i] = 0;
        else {
            sun[i] = 255;
            if (i >= 16 * 16 && i < 18 * 16) { // eyes
                sun[i] = 0;
                sun[i] |= ((i - 16 * 16) & 3) << 5;
            }
        }
    }
}

void draw_pixel(int x, int y, FILE *fp) {
    int i, j;

    for (j = y * WIDTH; j < y * WIDTH + WIDTH; j++) {
        for (i = x; i < x + 3; i++) {
            if (i >= 0 && i < WIDTH) {
                fprintf(fp, "%c", sun[j + i]);
            }
        }
    }
}

void generate_art(const char *filename) {
    FILE *fp;
    int i, j;

    fp = fopen(filename, "wb");

    for (j = 0; j < HEIGHT; j++) {
        for (i = 0; i < WIDTH; i++) {
            draw_pixel(i, j, fp);
            if (i != WIDTH - 1)
                fputc('\n', fp);
        }
    }

    fclose(fp);
}

int main() {
    point p;
    char input[10];

    init_sun();

    printf("Enter output file name (pixelart.bin): ");
    scanf("%s", input);

    p.x = 16;
    p.y = 16;

    generate_art(input);

    printf("Generating a smiley sun image '%s'...\nDone!", input);

    return 0;
}