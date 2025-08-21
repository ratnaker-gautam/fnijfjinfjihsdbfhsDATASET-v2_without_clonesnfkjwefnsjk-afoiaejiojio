//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VALUE_LENGTH 100

typedef struct {
    char *name;
    int value;
} Color;

Color colors[] = {
    {"black", 0},
    {"white", 1},
    {"red", 2},
    {"green", 3},
    {"blue", 4},
    {"yellow", 5},
    {"purple", 6},
    {"orange", 7},
    {"gray", 8},
    {"pink", 9},
    {"cyan", 10},
    {"brown", 11},
    {"skyblue", 12},
    {"navy", 13},
    {"gold", 14},
    {"darkred", 15},
    {"darkgreen", 16},
    {"darkblue", 17},
    {"darkyellow", 18},
    {"darkpurple", 19},
    {"darkorange", 20},
    {"darkgray", 21},
    {"darkpink", 22},
    {"darkcyan", 23},
    {"darkbrown", 24},
    {"darkskyblue", 25},
    {"darknavy", 26},
    {"darkgold", 27}
};

int main() {
    int numColors = sizeof(colors) / sizeof(Color);
    char input[MAX_VALUE_LENGTH];

    printf("Enter a color name: ");
    fgets(input, MAX_VALUE_LENGTH, stdin);

    int i;
    for (i = 0; i < numColors; i++) {
        if (strcmp(colors[i].name, input) == 0) {
            printf("Color code: %d\n", colors[i].value);
            return 0;
        }
    }

    printf("Invalid color name.\n");
    return 1;
}