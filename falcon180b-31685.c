//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 80
#define MAX_COLOR_NAMES 16

typedef struct {
    char name[MAX_LINE_LENGTH];
    char hex[8];
} color_name_t;

color_name_t color_names[MAX_COLOR_NAMES] = {
    {"black", "000000"},
    {"white", "FFFFFF"},
    {"red", "FF0000"},
    {"green", "00FF00"},
    {"blue", "0000FF"},
    {"yellow", "FFFF00"},
    {"cyan", "00FFFF"},
    {"magenta", "FF00FF"},
    {"gray", "888888"},
    {"light_gray", "CCCCCC"},
    {"dark_gray", "444444"},
    {"light_red", "FF5555"},
    {"light_green", "55FF55"},
    {"light_blue", "5555FF"},
    {"light_yellow", "FFFF55"}
};

int main() {
    char input_line[MAX_LINE_LENGTH];
    char *color_name = NULL;
    char hex_color[8];

    printf("Enter a color name: ");
    fgets(input_line, MAX_LINE_LENGTH, stdin);
    color_name = strtok(input_line, "\n");

    if (color_name == NULL) {
        printf("Invalid input.\n");
        return 1;
    }

    int i;
    for (i = 0; i < MAX_COLOR_NAMES; i++) {
        if (strcmp(color_name, color_names[i].name) == 0) {
            strcpy(hex_color, color_names[i].hex);
            break;
        }
    }

    if (i == MAX_COLOR_NAMES) {
        printf("Invalid color name.\n");
        return 1;
    }

    printf("Hex color code: %s\n", hex_color);

    return 0;
}