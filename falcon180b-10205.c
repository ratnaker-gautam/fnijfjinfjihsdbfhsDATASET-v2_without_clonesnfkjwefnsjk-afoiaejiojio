//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COLOR_NAME_LENGTH 80

enum {
    COLOR_INVALID = 0,
    COLOR_RED,
    COLOR_GREEN,
    COLOR_BLUE,
    COLOR_YELLOW,
    COLOR_MAGENTA,
    COLOR_CYAN,
    COLOR_WHITE,
    COLOR_BLACK,
    COLOR_GRAY,
    COLOR_LIGHT_RED,
    COLOR_LIGHT_GREEN,
    COLOR_LIGHT_BLUE,
    COLOR_LIGHT_YELLOW,
    COLOR_LIGHT_MAGENTA,
    COLOR_LIGHT_CYAN,
    COLOR_LIGHT_WHITE
};

struct color_name {
    char name[MAX_COLOR_NAME_LENGTH];
    int color_code;
};

int main() {
    struct color_name color_names[] = {
        {"red", COLOR_RED},
        {"green", COLOR_GREEN},
        {"blue", COLOR_BLUE},
        {"yellow", COLOR_YELLOW},
        {"magenta", COLOR_MAGENTA},
        {"cyan", COLOR_CYAN},
        {"white", COLOR_WHITE},
        {"black", COLOR_BLACK},
        {"gray", COLOR_GRAY},
        {"light red", COLOR_LIGHT_RED},
        {"light green", COLOR_LIGHT_GREEN},
        {"light blue", COLOR_LIGHT_BLUE},
        {"light yellow", COLOR_LIGHT_YELLOW},
        {"light magenta", COLOR_LIGHT_MAGENTA},
        {"light cyan", COLOR_LIGHT_CYAN},
        {"light white", COLOR_LIGHT_WHITE}
    };

    int num_colors = sizeof(color_names) / sizeof(color_names[0]);

    char input_buffer[80];
    char *token;
    int color_code;

    printf("Enter a color name or code: ");
    fgets(input_buffer, sizeof(input_buffer), stdin);

    token = strtok(input_buffer, " ");
    if (token == NULL) {
        printf("Invalid input.\n");
        return 1;
    }

    if (isdigit(token[0])) {
        color_code = atoi(token);
    } else {
        for (int i = 0; i < num_colors; i++) {
            if (strcmp(token, color_names[i].name) == 0) {
                color_code = color_names[i].color_code;
                break;
            }
        }

        if (color_code == COLOR_INVALID) {
            printf("Invalid color name.\n");
            return 1;
        }
    }

    printf("Color code: %d\n", color_code);

    return 0;
}