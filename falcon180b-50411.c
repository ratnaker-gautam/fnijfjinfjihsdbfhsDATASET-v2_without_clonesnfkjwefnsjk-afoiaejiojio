//Falcon-180B DATASET v1.0 Category: Image Editor ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 100
#define HEIGHT 100
#define MAX_COLORS 256

typedef struct {
    int r;
    int g;
    int b;
} Color;

Color palette[MAX_COLORS];
int num_colors;

void init_palette() {
    num_colors = 0;
    memset(palette, 0, sizeof(palette));
}

void add_color(int r, int g, int b) {
    if (num_colors >= MAX_COLORS) {
        printf("Error: Too many colors!\n");
        return;
    }
    palette[num_colors++] = (Color) {r, g, b};
}

int get_color_index(int r, int g, int b) {
    for (int i = 0; i < num_colors; i++) {
        if (palette[i].r == r && palette[i].g == g && palette[i].b == b) {
            return i;
        }
    }
    add_color(r, g, b);
    return num_colors - 1;
}

void draw_pixel(int x, int y, int color_index) {
    printf("%c%c%c", 27, 91 + color_index, 48);
    printf("%c%c", 27, 91 + color_index);
    for (int i = 0; i < (WIDTH - x); i++) {
        printf(" ");
    }
    printf("%c%c", 27, 91 + color_index);
    printf("%c%c", 27, 91 + color_index);
    for (int i = 0; i < (HEIGHT - y); i++) {
        printf(" ");
    }
    printf("%c%c", 27, 91 + color_index);
}

int main() {
    init_palette();
    draw_pixel(0, 0, 0);
    draw_pixel(WIDTH - 1, 0, 0);
    draw_pixel(0, HEIGHT - 1, 0);
    draw_pixel(WIDTH - 1, HEIGHT - 1, 0);

    return 0;
}