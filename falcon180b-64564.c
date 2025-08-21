//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLORS 256

typedef struct {
    char name[20];
    char hex[8];
    int r, g, b;
} color;

color colors[MAX_COLORS];

void init_colors() {
    int i;
    for (i = 0; i < MAX_COLORS; i++) {
        sprintf(colors[i].hex, "#%02x%02x%02x", i, i, i);
        colors[i].r = i;
        colors[i].g = i;
        colors[i].b = i;
    }
}

int get_color_index(char *name) {
    int i;
    for (i = 0; i < MAX_COLORS; i++) {
        if (strcmp(name, colors[i].name) == 0) {
            return i;
        }
    }
    return -1;
}

void convert_color(int index, int *r, int *g, int *b) {
    if (index >= 0 && index < MAX_COLORS) {
        *r = colors[index].r;
        *g = colors[index].g;
        *b = colors[index].b;
    } else {
        printf("Invalid color index: %d\n", index);
    }
}

int main() {
    int choice, color_index;
    char name[20];

    init_colors();

    while (1) {
        printf("1. Convert color\n2. Exit\n");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Enter color name: ");
            scanf("%s", name);

            color_index = get_color_index(name);
            if (color_index >= 0) {
                convert_color(color_index, &colors[color_index].r, &colors[color_index].g, &colors[color_index].b);
            }
        } else if (choice == 2) {
            break;
        } else {
            printf("Invalid choice\n");
        }
    }

    return 0;
}