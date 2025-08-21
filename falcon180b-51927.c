//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLORS 1000

struct color {
    char name[20];
    int value;
};

struct color color_list[MAX_COLORS];
int num_colors;

void add_color(char* name, int value) {
    if (num_colors >= MAX_COLORS) {
        printf("Error: Maximum number of colors reached.\n");
        exit(1);
    }
    strcpy(color_list[num_colors].name, name);
    color_list[num_colors].value = value;
    num_colors++;
}

int find_color(char* name) {
    for (int i = 0; i < num_colors; i++) {
        if (strcmp(color_list[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void print_colors() {
    printf("Available colors:\n");
    for (int i = 0; i < num_colors; i++) {
        printf("%s (%d)\n", color_list[i].name, color_list[i].value);
    }
}

int main() {
    add_color("red", 0xff0000);
    add_color("green", 0x00ff00);
    add_color("blue", 0x0000ff);
    add_color("yellow", 0xffff00);
    add_color("purple", 0xff00ff);
    add_color("cyan", 0x00ffff);
    add_color("white", 0xffffff);
    add_color("black", 0x000000);
    add_color("gray", 0x808080);
    num_colors = 9;

    char input[20];
    while (1) {
        printf("Enter a color name or type 'list' to see available colors: ");
        scanf("%s", input);
        if (strcmp(input, "list") == 0) {
            print_colors();
        } else {
            int color_index = find_color(input);
            if (color_index == -1) {
                printf("Error: Color not found.\n");
            } else {
                printf("Color value: %d\n", color_list[color_index].value);
            }
        }
    }

    return 0;
}