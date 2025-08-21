//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_NAME_LEN 10
#define MAX_COLOR_VALUE_LEN 8

enum {
    COLOR_BLACK = 0,
    COLOR_RED,
    COLOR_GREEN,
    COLOR_YELLOW,
    COLOR_BLUE,
    COLOR_MAGENTA,
    COLOR_CYAN,
    COLOR_WHITE,
    COLOR_DEFAULT = COLOR_WHITE,
    COLOR_COUNT
};

struct color {
    char *name;
    char *value;
};

static struct color colors[] = {
    {"black", "\033[0;30m"},
    {"red", "\033[0;31m"},
    {"green", "\033[0;32m"},
    {"yellow", "\033[0;33m"},
    {"blue", "\033[0;34m"},
    {"magenta", "\033[0;35m"},
    {"cyan", "\033[0;36m"},
    {"white", "\033[0;37m"},
};

static int color_count = COLOR_COUNT;

void init_colors() {
    for (int i = 0; i < color_count; i++) {
        printf("%s = %s\n", colors[i].name, colors[i].value);
    }
}

char *get_color_value(char *color_name) {
    for (int i = 0; i < color_count; i++) {
        if (strcmp(color_name, colors[i].name) == 0) {
            return colors[i].value;
        }
    }
    printf("Invalid color: %s\n", color_name);
    exit(1);
}

int main() {
    init_colors();

    char input[MAX_COLOR_NAME_LEN + 1];
    char output[MAX_COLOR_VALUE_LEN + 1];

    while (1) {
        printf("Enter a color name: ");
        fgets(input, MAX_COLOR_NAME_LEN, stdin);
        input[strcspn(input, "\n")] = '\0';

        char *color_value = get_color_value(input);
        strcpy(output, color_value);
        printf("Color value: %s\n", output);
    }

    return 0;
}