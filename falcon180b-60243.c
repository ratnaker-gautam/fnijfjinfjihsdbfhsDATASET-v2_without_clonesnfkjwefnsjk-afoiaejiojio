//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COLORS 16

struct color_code {
    char name[10];
    char hex[8];
};

char *color_names[] = {"BLACK", "RED", "GREEN", "YELLOW", "BLUE", "MAGENTA", "CYAN", "WHITE"};

int get_color_index(char *name) {
    for (int i = 0; i < sizeof(color_names) / sizeof(char *); i++) {
        if (strcmp(name, color_names[i]) == 0) {
            return i;
        }
    }
    return -1;
}

void print_color_codes(struct color_code *colors, int count) {
    printf("Color Name\t\tHex Code\n");
    printf("-------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-10s\t%s\n", colors[i].name, colors[i].hex);
    }
}

int main() {
    int num_colors = 0;
    struct color_code colors[MAX_COLORS];

    char input[100];
    printf("Enter color names (up to %d): ", MAX_COLORS);
    fgets(input, sizeof(input), stdin);

    char *token = strtok(input, " ");
    while (token!= NULL) {
        int color_index = get_color_index(token);
        if (color_index >= 0) {
            strcpy(colors[num_colors].name, token);
            sprintf(colors[num_colors].hex, "#%02X%02X%02X", color_index * 16, color_index * 16, color_index * 16);
            num_colors++;
        }
        token = strtok(NULL, " ");
    }

    print_color_codes(colors, num_colors);

    return 0;
}