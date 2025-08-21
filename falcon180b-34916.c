//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1000

enum Color {
    RED = 1,
    GREEN = 2,
    BLUE = 3
};

struct ColorCode {
    enum Color color;
    char code[MAX_LENGTH];
};

char *color_to_code(enum Color color) {
    switch (color) {
        case RED:
            return "FF0000";
        case GREEN:
            return "00FF00";
        case BLUE:
            return "0000FF";
        default:
            return "000000";
    }
}

enum Color code_to_color(char *code) {
    if (strncmp(code, "FF0000", 6) == 0) {
        return RED;
    } else if (strncmp(code, "00FF00", 6) == 0) {
        return GREEN;
    } else if (strncmp(code, "0000FF", 6) == 0) {
        return BLUE;
    } else {
        return -1;
    }
}

int main() {
    struct ColorCode color_codes[] = {
        {RED, "Red"},
        {GREEN, "Green"},
        {BLUE, "Blue"}
    };

    int num_color_codes = sizeof(color_codes) / sizeof(struct ColorCode);

    printf("Enter a color code (e.g. FF0000 for red): ");
    char input_code[MAX_LENGTH];
    fgets(input_code, MAX_LENGTH, stdin);

    enum Color input_color = code_to_color(input_code);

    if (input_color == -1) {
        printf("Invalid color code.\n");
        return 1;
    }

    for (int i = 0; i < num_color_codes; i++) {
        if (color_codes[i].color == input_color) {
            printf("%s = %s\n", color_codes[i].code, input_code);
            return 0;
        }
    }

    printf("Invalid color code.\n");
    return 1;
}