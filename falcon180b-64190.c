//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLORS 256

typedef struct {
    char *name;
    int code;
} Color;

Color colors[MAX_COLORS];
int num_colors = 0;

void add_color(char *name, int code) {
    if (num_colors >= MAX_COLORS) {
        printf("Error: too many colors\n");
        return;
    }
    colors[num_colors].name = strdup(name);
    colors[num_colors].code = code;
    num_colors++;
}

void print_colors() {
    printf("Color Name\tColor Code\n");
    for (int i = 0; i < num_colors; i++) {
        printf("%s\t\t%d\n", colors[i].name, colors[i].code);
    }
}

int main() {
    add_color("red", 31);
    add_color("green", 32);
    add_color("yellow", 33);
    add_color("blue", 34);
    add_color("magenta", 35);
    add_color("cyan", 36);
    add_color("white", 37);
    add_color("light gray", 90);
    add_color("dark gray", 100);
    add_color("light red", 91);
    add_color("light green", 92);
    add_color("light yellow", 93);
    add_color("light blue", 94);
    add_color("light magenta", 95);
    add_color("light cyan", 96);
    add_color("white", 97);
    print_colors();
    return 0;
}