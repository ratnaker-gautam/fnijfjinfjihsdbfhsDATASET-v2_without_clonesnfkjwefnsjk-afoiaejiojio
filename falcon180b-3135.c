//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_CODES 20
#define MAX_COLOR_NAME_LEN 20
#define MAX_COLOR_VALUE_LEN 8

struct color {
    char name[MAX_COLOR_NAME_LEN];
    char value[MAX_COLOR_VALUE_LEN];
};

void add_color_code(struct color *colors, int num_colors, char *name, char *value) {
    if (num_colors >= MAX_COLOR_CODES) {
        printf("Error: Maximum number of color codes reached.\n");
        exit(1);
    }

    strcpy(colors[num_colors].name, name);
    strcpy(colors[num_colors].value, value);

    num_colors++;
}

int main() {
    FILE *fp;
    char line[1024];
    char *token;
    int num_colors = 0;
    struct color colors[MAX_COLOR_CODES];

    // Initialize color codes
    add_color_code(colors, num_colors, "Black", "#000000");
    add_color_code(colors, num_colors, "White", "#FFFFFF");
    add_color_code(colors, num_colors, "Red", "#FF0000");
    add_color_code(colors, num_colors, "Green", "#00FF00");
    add_color_code(colors, num_colors, "Blue", "#0000FF");

    // Read color codes from file
    fp = fopen("color_codes.txt", "r");

    if (fp == NULL) {
        printf("Error: Unable to open file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, ",");
        while (token!= NULL) {
            if (num_colors >= MAX_COLOR_CODES) {
                printf("Error: Maximum number of color codes reached.\n");
                exit(1);
            }

            add_color_code(colors, num_colors, token, token);

            num_colors++;

            token = strtok(NULL, ",");
        }
    }

    fclose(fp);

    // Print color codes
    printf("Color Codes:\n");
    for (int i = 0; i < num_colors; i++) {
        printf("%s: %s\n", colors[i].name, colors[i].value);
    }

    return 0;
}