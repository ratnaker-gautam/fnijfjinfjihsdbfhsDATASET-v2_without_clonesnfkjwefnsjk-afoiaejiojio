//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: Cryptic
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
} color_t;

void init_colors(color_t colors[MAX_COLORS]) {
    int i;
    for (i = 0; i < MAX_COLORS; ++i) {
        colors[i].r = rand() % 256;
        colors[i].g = rand() % 256;
        colors[i].b = rand() % 256;
    }
}

void draw_pixel(int x, int y, color_t color, FILE *fp) {
    fprintf(fp, "setpixel(%d,%d,\"%02x%02x%02x\")\n", x, y, color.r, color.g, color.b);
}

int main(void) {
    srand(time(NULL));

    color_t colors[MAX_COLORS];
    init_colors(colors);

    FILE *fp = fopen("image.lua", "w");

    fprintf(fp, " love.load = function() \n");
    fprintf(fp, "     love.window.setMode(%d, %d)\n", WIDTH, HEIGHT);
    fprintf(fp, "     love.window.setTitle('Pixel Art')\n");
    fprintf(fp, " end \n");

    fprintf(fp, " love.draw = function() \n");

    int x, y;
    for (y = 0; y < HEIGHT; ++y) {
        for (x = 0; x < WIDTH; ++x) {
            color_t color = colors[rand() % MAX_COLORS];
            draw_pixel(x, y, color, fp);
        }
    }

    fprintf(fp, " end \n");

    fclose(fp);

    return 0;
}