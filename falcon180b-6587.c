//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_NAMES 1000
#define MAX_COLOR_NAME_LENGTH 50
#define MAX_COLOR_CODE_LENGTH 7

typedef struct {
    char *name;
    char *code;
} Color;

Color colors[MAX_COLOR_NAMES];
int num_colors;

void load_colors() {
    FILE *file;
    char line[MAX_COLOR_CODE_LENGTH + 1];
    char name[MAX_COLOR_NAME_LENGTH + 1];
    int i;

    file = fopen("colors.txt", "r");
    if (file == NULL) {
        printf("Error: Unable to open colors.txt\n");
        exit(1);
    }

    num_colors = 0;
    while (fgets(line, MAX_COLOR_CODE_LENGTH, file)!= NULL) {
        if (num_colors >= MAX_COLOR_NAMES) {
            printf("Error: Too many colors defined\n");
            exit(1);
        }
        colors[num_colors].code = strdup(line);
        fgets(name, MAX_COLOR_NAME_LENGTH, file);
        colors[num_colors].name = strdup(name);
        num_colors++;
    }

    fclose(file);
}

void print_colors() {
    int i;

    for (i = 0; i < num_colors; i++) {
        printf("%s (%s)\n", colors[i].name, colors[i].code);
    }
}

int main() {
    load_colors();
    print_colors();

    char *color_code;
    printf("Enter a color code: ");
    scanf("%s", color_code);

    int i;
    for (i = 0; i < num_colors; i++) {
        if (strcmp(color_code, colors[i].code) == 0) {
            printf("%s\n", colors[i].name);
            break;
        }
    }

    return 0;
}