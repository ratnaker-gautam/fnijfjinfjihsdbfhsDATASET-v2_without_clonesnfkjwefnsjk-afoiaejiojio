//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLORS 256
#define MAX_COLOR_NAME_LEN 32

typedef struct {
    char name[MAX_COLOR_NAME_LEN];
    int hex_value;
} Color;

Color colors[MAX_COLORS];
int num_colors = 0;

void add_color(char *name, int hex_value) {
    if (num_colors >= MAX_COLORS) {
        printf("Error: too many colors!\n");
        exit(1);
    }
    strncpy(colors[num_colors].name, name, MAX_COLOR_NAME_LEN);
    colors[num_colors].hex_value = hex_value;
    num_colors++;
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

    char input[MAX_COLOR_NAME_LEN];
    printf("Enter a color name or hex value: ");
    scanf("%s", input);

    if (strlen(input) == 6 && input[0] == '#') {
        int hex_value = 0;
        for (int i = 1; i < strlen(input); i++) {
            if (input[i] >= '0' && input[i] <= '9') {
                hex_value = hex_value * 16 + input[i] - '0';
            } else if (input[i] >= 'a' && input[i] <= 'f') {
                hex_value = hex_value * 16 + input[i] - 'a' + 10;
            } else {
                printf("Invalid hex value: %s\n", input);
                exit(1);
            }
        }
        for (int i = 0; i < num_colors; i++) {
            if (colors[i].hex_value == hex_value) {
                printf("%s\n", colors[i].name);
                return 0;
            }
        }
        printf("Unknown color: %s\n", input);
    } else {
        for (int i = 0; i < num_colors; i++) {
            if (strcmp(input, colors[i].name) == 0) {
                printf("%s\n", input);
                return 0;
            }
        }
        printf("Unknown color: %s\n", input);
    }

    return 0;
}