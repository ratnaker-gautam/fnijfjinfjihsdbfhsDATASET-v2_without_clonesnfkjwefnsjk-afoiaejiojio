//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLORS 256
#define MAX_COLOR_NAME_LENGTH 32

typedef struct {
    char name[MAX_COLOR_NAME_LENGTH];
    int hex;
    int rgb[3];
} color_t;

static color_t colors[MAX_COLORS];

void init_colors() {
    int i;
    for (i = 0; i < MAX_COLORS; i++) {
        sprintf(colors[i].name, "color_%d", i);
        colors[i].hex = i;
        colors[i].rgb[0] = colors[i].rgb[1] = colors[i].rgb[2] = i;
    }
}

int get_color_index(const char *name) {
    int i;
    for (i = 0; i < MAX_COLORS; i++) {
        if (strcmp(name, colors[i].name) == 0) {
            return i;
        }
    }
    return -1;
}

void print_color(int index) {
    color_t color = colors[index];
    printf("%s (#%06X) -> (%d, %d, %d)\n", color.name, color.hex, color.rgb[0], color.rgb[1], color.rgb[2]);
}

int main(int argc, char *argv[]) {
    init_colors();

    int i;
    for (i = 1; i < argc; i++) {
        int color_index = get_color_index(argv[i]);
        if (color_index >= 0) {
            print_color(color_index);
        } else {
            printf("Invalid color name: %s\n", argv[i]);
        }
    }

    return 0;
}