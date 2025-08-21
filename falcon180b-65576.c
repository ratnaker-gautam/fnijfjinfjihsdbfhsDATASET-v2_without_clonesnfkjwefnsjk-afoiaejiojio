//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_NAMES 256
#define MAX_COLOR_CODES 256

typedef struct {
    char *name;
    int code;
} Color;

Color colors[MAX_COLOR_NAMES];
int num_colors = 0;

void add_color(char *name, int code) {
    if (num_colors >= MAX_COLOR_NAMES) {
        printf("Error: Too many colors!\n");
        exit(1);
    }
    colors[num_colors].name = strdup(name);
    colors[num_colors].code = code;
    num_colors++;
}

int main() {
    add_color("red", 31);
    add_color("green", 32);
    add_color("yellow", 33);
    add_color("blue", 34);
    add_color("magenta", 35);
    add_color("cyan", 36);
    add_color("white", 37);

    char input[80];
    while (fgets(input, 80, stdin)) {
        char *color_name = strtok(input, " ");
        if (color_name == NULL) {
            printf("Error: Invalid input!\n");
            continue;
        }
        int color_code = 0;
        for (int i = 0; i < num_colors; i++) {
            if (strcmp(colors[i].name, color_name) == 0) {
                color_code = colors[i].code;
                break;
            }
        }
        if (color_code == 0) {
            printf("Error: Unknown color '%s'!\n", color_name);
        } else {
            printf("\033[0;%dm%s\033[0m", color_code, input);
        }
    }

    return 0;
}