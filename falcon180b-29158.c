//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_NAMES 1000

typedef struct {
    char *name;
    unsigned int hex;
} Color;

Color color_table[MAX_COLOR_NAMES];
int num_colors = 0;

void add_color(char *name, unsigned int hex) {
    if (num_colors >= MAX_COLOR_NAMES) {
        printf("Error: Too many colors defined.\n");
        exit(1);
    }
    color_table[num_colors].name = strdup(name);
    color_table[num_colors].hex = hex;
    num_colors++;
}

unsigned int name_to_hex(char *name) {
    int i;
    for (i = 0; i < num_colors; i++) {
        if (strcmp(name, color_table[i].name) == 0) {
            return color_table[i].hex;
        }
    }
    printf("Error: Color '%s' not found.\n", name);
    exit(1);
}

int main() {
    add_color("red", 0xff0000);
    add_color("green", 0x00ff00);
    add_color("blue", 0x0000ff);
    add_color("yellow", 0xffff00);
    add_color("cyan", 0x00ffff);
    add_color("magenta", 0xff00ff);
    add_color("white", 0xffffff);
    add_color("black", 0x000000);

    char input[100];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        char *color_name;
        char *output_format = "Color name: %s\nHex code: #%06x\n";
        if ((color_name = strtok(input, " ")) == NULL) {
            printf("Error: Invalid input.\n");
            continue;
        }
        unsigned int hex_code = name_to_hex(color_name);
        printf(output_format, color_name, hex_code);
    }
    return 0;
}