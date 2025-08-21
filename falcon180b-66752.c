//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLORS 256

struct color {
    char name[20];
    int value;
};

struct color colors[MAX_COLORS];
int num_colors;

void add_color(char* name, int value) {
    if (num_colors >= MAX_COLORS) {
        printf("Error: Too many colors defined.\n");
        exit(1);
    }

    strcpy(colors[num_colors].name, name);
    colors[num_colors].value = value;
    num_colors++;
}

int main() {
    add_color("red", 0xFF0000);
    add_color("green", 0x00FF00);
    add_color("blue", 0x0000FF);

    char input[100];
    while (fgets(input, sizeof(input), stdin)) {
        char* color_name = strtok(input, " ");
        int value = strtol(strtok(NULL, " "), NULL, 16);

        struct color* color = NULL;
        for (int i = 0; i < num_colors; i++) {
            if (strcmp(colors[i].name, color_name) == 0) {
                color = &colors[i];
                break;
            }
        }

        if (color == NULL) {
            printf("Error: Color '%s' not found.\n", color_name);
            continue;
        }

        printf("%s -> %06X\n", color_name, value);
        printf("%s -> %s\n", color_name, color->name);
        printf("%06X -> %s\n", value, color->name);
        printf("\n");
    }

    return 0;
}