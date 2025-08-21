//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_NUM_COLORS 16

typedef struct {
    char name[32];
    int value;
} Color;

Color colors[MAX_NUM_COLORS];
int num_colors;

void init_colors() {
    num_colors = 0;
    colors[num_colors++] = (Color) { "black", 0 };
    colors[num_colors++] = (Color) { "white", 1 };
    colors[num_colors++] = (Color) { "red", 2 };
    colors[num_colors++] = (Color) { "green", 3 };
    colors[num_colors++] = (Color) { "blue", 4 };
    colors[num_colors++] = (Color) { "yellow", 5 };
    colors[num_colors++] = (Color) { "magenta", 6 };
    colors[num_colors++] = (Color) { "cyan", 7 };
    colors[num_colors++] = (Color) { "gray", 8 };
    colors[num_colors++] = (Color) { "light_red", 9 };
    colors[num_colors++] = (Color) { "light_green", 10 };
    colors[num_colors++] = (Color) { "light_blue", 11 };
    colors[num_colors++] = (Color) { "light_yellow", 12 };
    colors[num_colors++] = (Color) { "light_magenta", 13 };
    colors[num_colors++] = (Color) { "light_cyan", 14 };
    colors[num_colors++] = (Color) { "light_gray", 15 };
}

int get_color_value(char* color_name) {
    int i;
    for (i = 0; i < num_colors; i++) {
        if (strcmp(color_name, colors[i].name) == 0) {
            return colors[i].value;
        }
    }
    return -1;
}

void print_color_code_table() {
    int i;
    printf("Color Name\tCode\n");
    printf("--------------------\n");
    for (i = 0; i < num_colors; i++) {
        printf("%-16s\t%d\n", colors[i].name, colors[i].value);
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    char color_name[32];
    int color_value;

    init_colors();
    print_color_code_table();

    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        sscanf(line, "%s %s", color_name, line);
        color_value = get_color_value(color_name);
        if (color_value == -1) {
            printf("Invalid color name: %s\n", color_name);
        } else {
            printf("\033[38;5;%dm%s\033[0m\n", color_value, line);
        }
    }

    return 0;
}