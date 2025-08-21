//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_COLOR 256

typedef struct {
    int r;
    int g;
    int b;
} Color;

Color palette[MAX_COLOR];

void init_palette() {
    int i;
    for (i = 0; i < MAX_COLOR; i++) {
        palette[i].r = rand() % 256;
        palette[i].g = rand() % 256;
        palette[i].b = rand() % 256;
    }
}

void draw_pixel(int x, int y, Color color) {
    int index = y * WIDTH + x;
    printf("%c", color.r < 16? '0' : 'A' + color.r - 16);
    printf("%c", color.g < 16? '0' : 'A' + color.g - 16);
    printf("%c", color.b < 16? '0' : 'A' + color.b - 16);
}

int main() {
    srand(time(NULL));
    init_palette();

    int x, y, color_index;
    while (1) {
        system("clear");
        printf("Enter x coordinate (0-%d): ", WIDTH - 1);
        scanf("%d", &x);
        printf("Enter y coordinate (0-%d): ", HEIGHT - 1);
        scanf("%d", &y);
        printf("Enter color index (0-%d): ", MAX_COLOR - 1);
        scanf("%d", &color_index);

        Color color = palette[color_index];
        draw_pixel(x, y, color);
    }

    return 0;
}