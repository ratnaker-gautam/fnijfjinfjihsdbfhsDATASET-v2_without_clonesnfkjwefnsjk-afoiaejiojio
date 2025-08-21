//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_COLORS 7
#define NUM_TYPES 3

typedef struct {
    char name[20];
    int value;
} Color;

Color colors[NUM_COLORS] = {
    {"red", 31},
    {"green", 32},
    {"yellow", 33},
    {"blue", 34},
    {"magenta", 35},
    {"cyan", 36},
    {"white", 37}
};

typedef struct {
    char name[20];
    int value;
} ColorType;

ColorType colorTypes[NUM_TYPES] = {
    {"normal", 0},
    {"bold", 1},
    {"underline", 4}
};

void printColor(int color, int type) {
    printf("\e[");
    if (type & 1)
        printf("1");
    if (type & 4)
        printf("4");
    printf("%dm", color);
}

int main() {
    srand(time(NULL));
    int color = rand() % NUM_COLORS;
    int type = rand() % NUM_TYPES;

    printf("Color: %s\n", colors[color].name);
    printf("Type: %s\n", colorTypes[type].name);

    printColor(colors[color].value, colorTypes[type].value);
    printf("Hello, World!\n");

    return 0;
}