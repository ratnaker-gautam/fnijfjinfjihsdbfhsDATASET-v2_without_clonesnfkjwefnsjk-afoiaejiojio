//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLORS 256

typedef struct {
    char name[20];
    unsigned int value;
} Color;

Color colors[MAX_COLORS];

int main() {
    int i, j, num_colors = 0;
    char line[100];

    // Initialize colors
    for (i = 0; i < MAX_COLORS; i++) {
        colors[i].value = i;
        strcpy(colors[i].name, "unknown");
    }

    // Read color names from file
    FILE *fp = fopen("colors.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open colors.txt\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *token = strtok(line, ",");
        int value = atoi(token);
        strcpy(colors[value].name, strtok(NULL, ","));
        num_colors++;
    }

    fclose(fp);

    // Convert color code
    char input[10];
    printf("Enter a color code (hex or name): ");
    fgets(input, sizeof(input), stdin);

    int color_value = -1;
    if (input[0] == '#') {
        sscanf(input, "#%02X%02X%02X", &colors[0].value, &colors[1].value, &colors[2].value);
        color_value = 0;
    } else {
        for (i = 0; i < num_colors; i++) {
            if (strcmp(input, colors[i].name) == 0) {
                color_value = colors[i].value;
                break;
            }
        }
    }

    if (color_value == -1) {
        printf("Invalid color code\n");
        return 1;
    }

    // Convert to RGB
    int r = (color_value >> 16) & 0xFF;
    int g = (color_value >> 8) & 0xFF;
    int b = color_value & 0xFF;

    printf("RGB: %d, %d, %d\n", r, g, b);

    return 0;
}