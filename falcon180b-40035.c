//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CODE_LENGTH 7

typedef struct {
    char *name;
    char code[MAX_CODE_LENGTH];
} Color;

Color colors[] = {
    {"Black", "\033[30m"},
    {"Red", "\033[31m"},
    {"Green", "\033[32m"},
    {"Yellow", "\033[33m"},
    {"Blue", "\033[34m"},
    {"Magenta", "\033[35m"},
    {"Cyan", "\033[36m"},
    {"White", "\033[37m"},
    {"Reset", "\033[0m"}
};

int main() {
    Color *color;
    char input[256];
    int i, n;

    printf("Enter a color name or code: ");
    fgets(input, sizeof(input), stdin);

    if (sscanf(input, "#%6[A-Fa-f0-9]", input+1) == 1) {
        for (i = 0; i < sizeof(colors)/sizeof(Color); i++) {
            if (strcmp(colors[i].code, input) == 0) {
                printf("%s\n", colors[i].name);
                return 0;
            }
        }

        printf("Invalid color code\n");
        return 1;
    }

    for (i = 0; i < sizeof(colors)/sizeof(Color); i++) {
        if (strcmp(colors[i].name, input) == 0) {
            printf("%s\n", colors[i].code);
            return 0;
        }
    }

    printf("Invalid color name\n");
    return 1;
}