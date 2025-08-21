//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: realistic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_COLOR_NAMES 256
#define MAX_COLOR_VALUE_LENGTH 8

struct color_name_value {
    char *name;
    char value[MAX_COLOR_VALUE_LENGTH];
};

int num_colors = 0;
struct color_name_value colors[MAX_COLOR_NAMES];

void add_color(char *name, char *value) {
    if (num_colors >= MAX_COLOR_NAMES) {
        printf("Error: Too many colors defined.\n");
        exit(1);
    }

    strncpy(colors[num_colors].name, name, MAX_COLOR_VALUE_LENGTH);
    strncpy(colors[num_colors].value, value, MAX_COLOR_VALUE_LENGTH);

    num_colors++;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <color_name>\n", argv[0]);
        return 1;
    }

    char *color_name = argv[1];
    int color_index = -1;

    for (int i = 0; i < num_colors; i++) {
        if (strcmp(colors[i].name, color_name) == 0) {
            color_index = i;
            break;
        }
    }

    if (color_index == -1) {
        printf("Error: Color '%s' not found.\n", color_name);
        return 1;
    }

    printf("Color '%s': %s\n", color_name, colors[color_index].value);

    return 0;
}