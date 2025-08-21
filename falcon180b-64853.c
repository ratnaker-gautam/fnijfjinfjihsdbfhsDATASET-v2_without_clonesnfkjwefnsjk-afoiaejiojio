//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 100
#define MAX_COLOR_LENGTH 10

enum color {
    RED = 31,
    GREEN = 32,
    YELLOW = 33,
    BLUE = 34,
    MAGENTA = 35,
    CYAN = 36,
    WHITE = 37,
    BLACK = 30
};

enum color get_color(char *color_str) {
    if (strcmp(color_str, "red") == 0) {
        return RED;
    } else if (strcmp(color_str, "green") == 0) {
        return GREEN;
    } else if (strcmp(color_str, "yellow") == 0) {
        return YELLOW;
    } else if (strcmp(color_str, "blue") == 0) {
        return BLUE;
    } else if (strcmp(color_str, "magenta") == 0) {
        return MAGENTA;
    } else if (strcmp(color_str, "cyan") == 0) {
        return CYAN;
    } else if (strcmp(color_str, "white") == 0) {
        return WHITE;
    } else if (strcmp(color_str, "black") == 0) {
        return BLACK;
    } else {
        return RED;
    }
}

void print_color(enum color color, char *text) {
    printf("\033[1;%dm%s\033[0m", color, text);
}

int main() {
    char line[MAX_LINE_LENGTH];
    char color_str[MAX_COLOR_LENGTH];
    enum color color = RED;

    printf("Enter a line of text to colorize: ");
    fgets(line, MAX_LINE_LENGTH, stdin);
    printf("Enter a color (red, green, yellow, blue, magenta, cyan, white, black): ");
    fgets(color_str, MAX_COLOR_LENGTH, stdin);
    color = get_color(color_str);

    printf("\n");
    print_color(color, line);

    return 0;
}