//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_NAMES 256

typedef struct {
    char *name;
    int value;
} ColorName;

ColorName color_names[MAX_COLOR_NAMES];
int num_color_names = 0;

void add_color_name(char *name, int value) {
    if (num_color_names >= MAX_COLOR_NAMES) {
        printf("Error: Too many color names defined.\n");
        exit(1);
    }

    color_names[num_color_names] = (ColorName) {
       .name = strdup(name),
       .value = value
    };

    num_color_names++;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <color_name>\n", argv[0]);
        return 1;
    }

    char *color_name = argv[1];
    int value = 0;

    for (int i = 0; i < num_color_names; i++) {
        if (strcmp(color_names[i].name, color_name) == 0) {
            value = color_names[i].value;
            break;
        }
    }

    if (value == 0) {
        printf("Error: Invalid color name.\n");
        return 1;
    }

    printf("RGB value for %s: %d\n", color_name, value);
    printf("Hex value for %s: #%06X\n", color_name, value);

    return 0;
}