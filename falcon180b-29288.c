//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COLOR_NAME_LENGTH 20
#define MAX_COLOR_VALUE_LENGTH 8
#define MAX_COLOR_FORMATS 4
#define MAX_LINE_LENGTH 1024

typedef struct {
    char name[MAX_COLOR_NAME_LENGTH];
    char value[MAX_COLOR_VALUE_LENGTH];
    int formats[MAX_COLOR_FORMATS];
} Color;

int main() {
    Color colors[] = {{"Black", "#000000", {0, 1, 2, 3}},
                     {"White", "#FFFFFF", {0, 1, 2, 3}},
                     {"Red", "#FF0000", {0, 1, 2, 3}},
                     {"Green", "#00FF00", {0, 1, 2, 3}},
                     {"Blue", "#0000FF", {0, 1, 2, 3}}};

    int num_colors = sizeof(colors) / sizeof(Color);
    int choice;
    char input[MAX_LINE_LENGTH];

    printf("Enter a color name or value (or type 'list' to see available colors):\n");
    fgets(input, MAX_LINE_LENGTH, stdin);

    if (strcmp(input, "list") == 0) {
        printf("Available colors:\n");
        for (int i = 0; i < num_colors; i++) {
            printf("%s\n", colors[i].name);
        }
    } else {
        int found = 0;
        for (int i = 0; i < num_colors; i++) {
            if (strcmp(colors[i].name, input) == 0 || strcmp(colors[i].value, input) == 0) {
                printf("Color name: %s\n", colors[i].name);
                printf("Color value: %s\n", colors[i].value);
                for (int j = 0; j < colors[i].formats[0]; j++) {
                    printf("Format %d: ", j + 1);
                    switch (colors[i].formats[j]) {
                        case 0:
                            printf("RGB\n");
                            break;
                        case 1:
                            printf("RGBA\n");
                            break;
                        case 2:
                            printf("HEX\n");
                            break;
                        case 3:
                            printf("HSL\n");
                            break;
                    }
                }
                found = 1;
                break;
            }
        }
        if (!found) {
            printf("Color not found.\n");
        }
    }

    return 0;
}