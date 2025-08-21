//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COLORS 256

typedef struct {
    char *name;
    int value;
} Color;

Color colors[MAX_COLORS];
int num_colors = 0;

void add_color(char *name, int value) {
    if (num_colors >= MAX_COLORS) {
        printf("Error: Too many colors defined!\n");
        exit(1);
    }

    colors[num_colors].name = strdup(name);
    colors[num_colors].value = value;
    num_colors++;
}

int get_color_value(char *name) {
    int i;

    for (i = 0; i < num_colors; i++) {
        if (strcmp(colors[i].name, name) == 0) {
            return colors[i].value;
        }
    }

    printf("Error: Unknown color '%s'\n", name);
    exit(1);
}

void print_usage() {
    printf("Usage: color-code <color>\n");
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        print_usage();
        return 1;
    }

    char *color_name = argv[1];
    int color_value = get_color_value(color_name);

    printf("The color code for %s is #%06X\n", color_name, color_value);

    return 0;
}