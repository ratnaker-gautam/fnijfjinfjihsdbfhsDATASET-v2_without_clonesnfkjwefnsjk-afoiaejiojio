//MISTRAL-7B DATASET v1.0 Category: Color Code Converter ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define RED_START "Red"
#define RED_END "red"
#define GREEN_START "Green"
#define GREEN_END "green"
#define BLUE_START "Blue"
#define BLUE_END "blue"

typedef struct {
    char name[10];
    int r;
    int g;
    int b;
} ColorCode;

ColorCode color_codes[] = {
    {RED_START, 255, 0, 0},
    {RED_END, 255, 0, 0},
    {GREEN_START, 0, 255, 0},
    {GREEN_END, 0, 255, 0},
    {BLUE_START, 0, 0, 255},
    {BLUE_END, 0, 0, 255},
};

int find_color_index(const char *str) {
    for (size_t i = 0; i < sizeof(color_codes) / sizeof(ColorCode); i++) {
        if (strcasecmp(str, color_codes[i].name) == 0) {
            return i;
        }
    }

    return -1;
}

int main() {
    char str[100];
    int index;
    ColorCode *color;

    while (fgets(str, sizeof(str), stdin) != NULL) {
        str[strcspn(str, "\n")] = '\0'; // remove newline character

        index = find_color_index(str);

        if (index >= 0) {
            color = &color_codes[index];
            printf("R: %d, G: %d, B: %d\n", color->r, color->g, color->b);
        } else {
            printf("Invalid color code: %s\n", str);
        }
    }

    return 0;
}