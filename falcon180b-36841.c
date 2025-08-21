//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: peaceful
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

    num_colors = 0;

    palette[num_colors++] = (Color){0, 0, 0};
    palette[num_colors++] = (Color){255, 255, 255};

    for (int i = 2; i < MAX_COLORS; i++) {
        int r = rand() % 256;
        int g = rand() % 256;
        int b = rand() % 256;
        palette[num_colors++] = (Color){r, g, b};
    }
}

void draw_pixel(int x, int y, Color color) {
    printf("#%02X%02X%02X", color.r, color.g, color.b);
}

int main() {
    init_palette();

    printf("<html>\n<head>\n");
    printf("<style>\n");
    printf("body {\n");
    printf("    background-color: black;\n");
    printf("}\n");
    printf("</style>\n</head>\n<body>\n");

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int index = rand() % num_colors;
            Color color = palette[index];
            draw_pixel(x, y, color);
        }
        printf("\n");
    }

    printf("</body>\n</html>\n");

    return 0;
}