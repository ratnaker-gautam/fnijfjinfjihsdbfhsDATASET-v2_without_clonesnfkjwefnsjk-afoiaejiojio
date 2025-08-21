//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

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
    {"Purple", "\033[35m"},
    {"Cyan", "\033[36m"},
    {"White", "\033[37m"},
    {"Reset", "\033[0m"}
};

int main() {
    char input[100];
    Color *selected_color;

    printf("Enter text to color:\n");
    fgets(input, 100, stdin);

    selected_color = &colors[0];
    printf("\033[0m");

    for (int i = 0; i < strlen(input); i++) {
        if (isalpha(input[i])) {
            printf("%s", selected_color->code);
            selected_color = &colors[0];
        } else {
            for (int j = 0; j < sizeof(colors)/sizeof(Color); j++) {
                if (strcmp(colors[j].name, "Reset") == 0) {
                    selected_color = &colors[0];
                    break;
                }
            }
        }

        printf("%c", input[i]);
    }

    return 0;
}