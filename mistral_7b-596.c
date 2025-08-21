//MISTRAL-7B DATASET v1.0 Category: Color Code Converter ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char r, g, b, name[32];
} Color;

Color palette[] = {
    {'R', 'R', 'R', "Red"},
    {'G', 'G', 'G', "Green"},
    {'B', 'B', 'B', "Blue"},
    {'C', 'M', 'Y', "Cyan"},
    {'M', 'C', 'Y', "Magenta"},
    {'Y', 'M', 'M', "Yellow"},
    {'K', 'C', 'K', "Black"},
    {'W', 'W', 'W', "White"},
};

#define MAX_COLOR 8

Color rgb_to_palette(int r, int g, int b) {
    Color best = palette[0];
    double min_diff = 1e6;

    for (int i = 0; i < MAX_COLOR; i++) {
        double diff = sqrt(pow(palette[i].r - r, 2) + pow(palette[i].g - g, 2) + pow(palette[i].b - b, 2));
        if (diff < min_diff) {
            best = palette[i];
            min_diff = diff;
        }
    }

    return best;
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Usage: %s <r> <g> <b>\n", argv[0]);
        return 1;
    }

    int r = atoi(argv[1]);
    int g = atoi(argv[2]);
    int b = atoi(argv[3]);

    Color color = rgb_to_palette(r, g, b);

    printf("The closest color in the palette to RGB(%d, %d, %d) is %s.\n", r, g, b, color.name);

    return 0;
}

#undef MAX_COLOR