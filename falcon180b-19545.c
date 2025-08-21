//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_COLORS 256
#define MAX_PIXELS WIDTH * HEIGHT

typedef struct {
    int r, g, b;
} Color;

Color palette[MAX_COLORS];
int num_colors;
int image[MAX_PIXELS];

void init_palette() {
    int i;
    for (i = 0; i < MAX_COLORS; i++) {
        palette[i].r = rand() % 256;
        palette[i].g = rand() % 256;
        palette[i].b = rand() % 256;
    }
    num_colors = MAX_COLORS;
}

void generate_image() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            image[i * WIDTH + j] = rand() % num_colors;
        }
    }
}

void save_image(char* filename) {
    FILE* fp = fopen(filename, "wb");
    if (!fp) {
        printf("Error: could not open file '%s'\n", filename);
        exit(1);
    }
    fwrite(image, sizeof(int), MAX_PIXELS, fp);
    fclose(fp);
}

int main() {
    init_palette();
    generate_image();
    save_image("image.bin");
    return 0;
}