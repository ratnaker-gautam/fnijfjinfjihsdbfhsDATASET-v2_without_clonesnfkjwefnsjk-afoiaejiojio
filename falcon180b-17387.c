//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_NAMES 256

typedef struct {
    char *name;
    int rgb;
} color_t;

color_t colors[MAX_COLOR_NAMES];

int main() {
    int i;
    char line[1024];
    color_t color;
    FILE *fp;

    fp = fopen("colors.txt", "r");
    if (fp == NULL) {
        printf("Error: Unable to open colors.txt\n");
        exit(1);
    }

    i = 0;
    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (i >= MAX_COLOR_NAMES) {
            printf("Error: Too many colors defined\n");
            exit(1);
        }
        color.name = strdup(line);
        color.rgb = 0;
        colors[i++] = color;
    }

    fclose(fp);

    printf("Enter a color name: ");
    scanf("%s", line);

    for (i = 0; i < MAX_COLOR_NAMES; i++) {
        if (strcmp(line, colors[i].name) == 0) {
            printf("RGB: %d\n", colors[i].rgb);
            return 0;
        }
    }

    printf("Color not found\n");
    return 1;
}