//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_NAMES 100

struct color_name {
    char *name;
    int value;
};

static struct color_name color_names[] = {
    {"black", 0},
    {"red", 1},
    {"green", 2},
    {"yellow", 3},
    {"blue", 4},
    {"magenta", 5},
    {"cyan", 6},
    {"white", 7},
    {"gray", 8},
    {"light_red", 9},
    {"light_green", 10},
    {"light_yellow", 11},
    {"light_blue", 12},
    {"light_magenta", 13},
    {"light_cyan", 14},
    {"light_white", 15}
};

int get_color_value(const char *name) {
    int i;
    for (i = 0; i < MAX_COLOR_NAMES; ++i) {
        if (strcmp(name, color_names[i].name) == 0) {
            return color_names[i].value;
        }
    }
    return -1;
}

int main() {
    int i;
    char input_buffer[1024];
    char color_name[32];
    int color_value;

    printf("Enter a color name or code: ");
    fgets(input_buffer, sizeof(input_buffer), stdin);

    if (sscanf(input_buffer, "#%6s", color_name) == 1) {
        color_value = strtol(color_name, NULL, 16);
        printf("Color code: #%06X\n", color_value);
        printf("Color name: ");
        for (i = 0; i < MAX_COLOR_NAMES; ++i) {
            if (color_names[i].value == color_value) {
                printf("%s\n", color_names[i].name);
                break;
            }
        }
    } else if (sscanf(input_buffer, "%s", color_name) == 1) {
        color_value = get_color_value(color_name);
        if (color_value!= -1) {
            printf("Color code: #%06X\n", color_value);
        } else {
            printf("Invalid color name.\n");
        }
    } else {
        printf("Invalid input.\n");
    }

    return 0;
}