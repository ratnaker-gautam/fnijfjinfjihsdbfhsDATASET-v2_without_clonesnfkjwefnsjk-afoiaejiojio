//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_COLORS 256

typedef struct {
    int r;
    int g;
    int b;
} Color;

Color palette[MAX_COLORS];
int num_colors;

void init_palette() {
    srand(time(NULL));

    for (int i = 0; i < MAX_COLORS; i++) {
        palette[i].r = rand() % 256;
        palette[i].g = rand() % 256;
        palette[i].b = rand() % 256;
    }

    num_colors = MAX_COLORS;
}

void draw_pixel(int x, int y, Color color) {
    printf("#%02X%02X%02X\n", color.r, color.g, color.b);
}

int main() {
    init_palette();

    printf("<table>\n");

    for (int y = 0; y < HEIGHT; y++) {
        printf("<tr>");

        for (int x = 0; x < WIDTH; x++) {
            int index = (y * WIDTH + x) % num_colors;
            Color color = palette[index];

            draw_pixel(x, y, color);
        }

        printf("</tr>\n");
    }

    printf("</table>\n");

    return 0;
}