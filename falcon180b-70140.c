//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_COLOR_NAME_LENGTH 100
#define MAX_COLOR_VALUE_LENGTH 10

typedef struct {
    char name[MAX_COLOR_NAME_LENGTH];
    char hex[MAX_COLOR_VALUE_LENGTH];
    int r, g, b;
} Color;

Color colors[] = {
    {"Black", "#000000", 0, 0, 0},
    {"White", "#FFFFFF", 255, 255, 255},
    {"Red", "#FF0000", 255, 0, 0},
    {"Green", "#00FF00", 0, 255, 0},
    {"Blue", "#0000FF", 0, 0, 255},
    {"Yellow", "#FFFF00", 255, 255, 0},
    {"Purple", "#800080", 128, 0, 128},
    {"Orange", "#FFA500", 255, 165, 0},
    {"Gray", "#808080", 128, 128, 128},
    {"Maroon", "#800000", 128, 0, 0},
    {"Olive", "#808000", 128, 128, 0},
    {"Navy", "#000080", 0, 0, 128},
    {"Lime", "#00FF00", 0, 255, 0},
    {"Teal", "#008080", 0, 128, 128},
    {"Silver", "#C0C0C0", 192, 192, 192},
    {"Brown", "#A52A2A", 165, 42, 42}
};

int num_colors = sizeof(colors) / sizeof(Color);

void print_colors() {
    printf("Color Name         Hex Code         RGB\n");
    printf("------------------ --------------- ------------------\n");
    for (int i = 0; i < num_colors; i++) {
        printf("%-20s %-20s %d, %d, %d\n", colors[i].name, colors[i].hex, colors[i].r, colors[i].g, colors[i].b);
    }
}

int main() {
    int choice;
    char input[MAX_COLOR_NAME_LENGTH];
    Color selected_color;

    print_colors();

    printf("\nEnter the number of the color you want to convert: ");
    scanf("%d", &choice);

    strcpy(selected_color.name, colors[choice].name);
    strcpy(selected_color.hex, colors[choice].hex);

    printf("\n%s = %s\n", selected_color.name, selected_color.hex);

    return 0;
}