//MISTRAL-7B DATASET v1.0 Category: Color Code Converter ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256
#define TOTAL_COLORS 16

typedef struct {
    char name[MAX_LENGTH];
    int rgb[TOTAL_COLORS];
} Color;

void parseColorName(char* name, Color* colors) {
    int i;
    char* token;

    strcpy(colors->name, name);

    token = strtok(name, ",");
    for (i = 0; i < TOTAL_COLORS; i++) {
        colors->rgb[i] = strtoul(token, NULL, 16);
        token = strtok(NULL, ",");
    }
}

void printColor(Color color) {
    printf("%s: RGB(%d, %d, %d)\n", color.name, color.rgb[0], color.rgb[1], color.rgb[2]);
}

int main(int argc, char** argv) {
    Color colors[MAX_LENGTH];
    int i, len;

    if (argc < 2) {
        printf("Usage: %s <color-names>\n", argv[0]);
        return 1;
    }

    len = argc - 1;

    for (i = 0; i < len; i++) {
        parseColorName(argv[i + 1], &colors[i]);
    }

    for (i = 0; i < len; i++) {
        printColor(colors[i]);
    }

    return 0;
}