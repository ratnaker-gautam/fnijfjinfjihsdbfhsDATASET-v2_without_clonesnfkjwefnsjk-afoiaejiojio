//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLORS 256

typedef struct {
    char name[20];
    int hex;
    int r;
    int g;
    int b;
} color;

color colors[MAX_COLORS];

int main() {
    int i, j, k;
    char line[100];
    FILE *file;

    // Initialize colors
    for (i = 0; i < MAX_COLORS; i++) {
        strcpy(colors[i].name, "");
        colors[i].hex = -1;
        colors[i].r = -1;
        colors[i].g = -1;
        colors[i].b = -1;
    }

    // Load colors from file
    file = fopen("colors.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        if (line[0] == '#') {
            sscanf(line, "#%s", colors[i].name);
        }
        else {
            sscanf(line, "%s %d %d %d", colors[i].name, &colors[i].hex, &colors[i].r, &colors[i].g);
        }
        i++;
    }

    fclose(file);

    // Convert colors
    for (i = 0; i < MAX_COLORS; i++) {
        if (colors[i].name[0]!= '\0') {
            printf("%s (%d, %d, %d)\n", colors[i].name, colors[i].r, colors[i].g, colors[i].b);
        }
    }

    return 0;
}