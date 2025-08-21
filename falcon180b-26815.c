//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_NAMES 256

struct color {
    char *name;
    int value;
};

int main() {
    struct color colors[MAX_COLOR_NAMES];
    int num_colors = 0;

    // Initialize color structs with default values
    for (int i = 0; i < MAX_COLOR_NAMES; i++) {
        colors[i].name = NULL;
        colors[i].value = -1;
    }

    // Add some predefined colors
    colors[num_colors++].name = "red";
    colors[num_colors++].value = 0xff0000;

    colors[num_colors++].name = "green";
    colors[num_colors++].value = 0x00ff00;

    colors[num_colors++].name = "blue";
    colors[num_colors++].value = 0x0000ff;

    colors[num_colors++].name = "yellow";
    colors[num_colors++].value = 0xffff00;

    // Read additional color names and values from standard input
    char input[1024];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        int value;
        if (sscanf(input, "%s %x", colors[num_colors].name, &value) == 2) {
            colors[num_colors].value = value;
            num_colors++;
        }
    }

    // Convert color names to values
    char *color_name = NULL;
    int color_value = -1;
    while ((color_name = fgets(input, sizeof(input), stdin))!= NULL) {
        for (int i = 0; i < num_colors; i++) {
            if (strcmp(colors[i].name, color_name) == 0) {
                color_value = colors[i].value;
                break;
            }
        }
        printf("Color name: %s\nColor value: %06x\n", color_name, color_value);
    }

    return 0;
}