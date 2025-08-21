//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define MAX_COLORS 256

typedef struct {
    int r, g, b;
} color_t;

void init_colors(color_t colors[MAX_COLORS]) {
    int i;
    for(i = 0; i < MAX_COLORS; i++) {
        colors[i].r = rand() % 256;
        colors[i].g = rand() % 256;
        colors[i].b = rand() % 256;
    }
}

void draw_pixel(int x, int y, color_t color) {
    printf("#%02X%02X%02X", color.r, color.g, color.b);
}

int main() {
    srand(time(NULL));

    color_t colors[MAX_COLORS];
    init_colors(colors);

    printf("<html>\n<head>\n");
    printf("<style>\n");
    printf("body {\n");
    printf("  background-color: #000;\n");
    printf("}\n");
    printf("</style>\n");
    printf("</head>\n<body>\n");

    int i, j;
    for(i = 0; i < HEIGHT; i++) {
        for(j = 0; j < WIDTH; j++) {
            draw_pixel(j, i, colors[rand() % MAX_COLORS]);
        }
        printf("\n");
    }

    printf("</body>\n</html>\n");

    return 0;
}