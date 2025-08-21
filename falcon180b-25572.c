//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: innovative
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

Color colors[MAX_COLORS];

void init_colors() {
    for (int i = 0; i < MAX_COLORS; i++) {
        colors[i].r = rand() % 256;
        colors[i].g = rand() % 256;
        colors[i].b = rand() % 256;
    }
}

void draw_pixel(int x, int y, Color color) {
    printf("#%02X%02X%02X", color.r, color.g, color.b);
}

int main() {
    srand(time(NULL));
    init_colors();

    printf("<html>\n<head>\n");
    printf("<style>\n");
    printf("body {\n");
    printf("    background-color: #000;\n");
    printf("}\n");
    printf("</style>\n");
    printf("</head>\n<body>\n");

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            Color color = colors[rand() % MAX_COLORS];
            draw_pixel(x, y, color);
        }
        printf("\n");
    }

    printf("</body>\n</html>");

    return 0;
}