//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLORS 256

typedef struct {
    char name[20];
    int value;
} Color;

Color colors[MAX_COLORS];
int num_colors = 0;

void add_color(char* name, int value) {
    if (num_colors >= MAX_COLORS) {
        printf("Error: Maximum number of colors reached.\n");
        exit(1);
    }

    strcpy(colors[num_colors].name, name);
    colors[num_colors].value = value;
    num_colors++;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <color_name>\n", argv[0]);
        exit(1);
    }

    char* color_name = argv[1];
    int color_value = 0;

    // Check if color is a known name
    for (int i = 0; i < num_colors; i++) {
        if (strcmp(colors[i].name, color_name) == 0) {
            color_value = colors[i].value;
            break;
        }
    }

    // Convert color to RGB
    if (color_value == 0) {
        printf("Error: Unknown color.\n");
        exit(1);
    }

    int r = (color_value >> 16) & 0xFF;
    int g = (color_value >> 8) & 0xFF;
    int b = color_value & 0xFF;

    // Print RGB values
    printf("RGB: %d, %d, %d\n", r, g, b);

    return 0;
}