//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLORS 256

typedef struct {
    char name[20];
    int value;
} Color;

Color colors[MAX_COLORS];

void initColors() {
    int i;
    for (i = 0; i < MAX_COLORS; i++) {
        sprintf(colors[i].name, "color%d", i);
        colors[i].value = i;
    }
}

int isColor(char* str) {
    int i;
    for (i = 0; i < MAX_COLORS; i++) {
        if (strcmp(str, colors[i].name) == 0) {
            return 1;
        }
    }
    return 0;
}

int main() {
    int i;
    char input[100];
    initColors();

    while (1) {
        printf("Enter a color (or 'quit' to exit): ");
        scanf("%s", input);
        if (strcmp(input, "quit") == 0) {
            break;
        }
        if (!isColor(input)) {
            printf("Invalid color.\n");
            continue;
        }
        printf("The value of %s is %d.\n", input, colors[i].value);
    }

    return 0;
}