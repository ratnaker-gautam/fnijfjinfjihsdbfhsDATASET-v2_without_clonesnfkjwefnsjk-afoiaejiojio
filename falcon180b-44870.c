//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_COLOR_NAME_LENGTH 64
#define MAX_COLOR_CODE_LENGTH 8

typedef struct {
    char name[MAX_COLOR_NAME_LENGTH];
    char code[MAX_COLOR_CODE_LENGTH];
} Color;

Color colors[] = {
    {"black", "\033[0;30m"},
    {"red", "\033[0;31m"},
    {"green", "\033[0;32m"},
    {"yellow", "\033[0;33m"},
    {"blue", "\033[0;34m"},
    {"purple", "\033[0;35m"},
    {"cyan", "\033[0;36m"},
    {"white", "\033[0;37m"}
};

int get_color_index(char *name) {
    for (int i = 0; i < sizeof(colors) / sizeof(Color); i++) {
        if (strcmp(colors[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void print_color_code(char *code) {
    printf("\033[0m");
}

int main() {
    char input[MAX_COLOR_NAME_LENGTH];
    bool exit_program = false;

    printf("Enter a color name or 'exit' to quit:\n");
    while (fgets(input, MAX_COLOR_NAME_LENGTH, stdin)!= NULL) {
        if (strcmp(input, "exit") == 0) {
            exit_program = true;
            break;
        }
        int color_index = get_color_index(input);
        if (color_index!= -1) {
            printf("%s", colors[color_index].code);
        } else {
            printf("Invalid color name.\n");
        }
    }

    return 0;
}