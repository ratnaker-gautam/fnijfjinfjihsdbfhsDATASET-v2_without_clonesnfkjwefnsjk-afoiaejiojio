//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLORS 100

struct color {
    char name[30];
    int red;
    int green;
    int blue;
};

struct color colors[MAX_COLORS];
int num_colors = 0;

void add_color(char *name, int red, int green, int blue) {
    if (num_colors >= MAX_COLORS) {
        printf("Error: Maximum number of colors reached.\n");
        return;
    }
    strcpy(colors[num_colors].name, name);
    colors[num_colors].red = red;
    colors[num_colors].green = green;
    colors[num_colors].blue = blue;
    num_colors++;
}

int get_color_index(char *name) {
    for (int i = 0; i < num_colors; i++) {
        if (strcmp(colors[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    add_color("red", 255, 0, 0);
    add_color("green", 0, 255, 0);
    add_color("blue", 0, 0, 255);
    add_color("white", 255, 255, 255);
    add_color("black", 0, 0, 0);
    add_color("yellow", 255, 255, 0);
    add_color("cyan", 0, 255, 255);
    add_color("magenta", 255, 0, 255);
    add_color("orange", 255, 128, 0);

    char input[30];
    while (1) {
        printf("Enter a color name or type 'quit' to exit: ");
        scanf("%s", input);
        if (strcmp(input, "quit") == 0) {
            break;
        }
        int index = get_color_index(input);
        if (index == -1) {
            printf("Error: Color not found.\n");
        } else {
            printf("RGB values for %s: %d, %d, %d\n", colors[index].name, colors[index].red, colors[index].green, colors[index].blue);
        }
    }

    return 0;
}