//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_COLOR_NAME_LENGTH 16
#define MAX_COLOR_VALUE_LENGTH 8

typedef struct {
    char name[MAX_COLOR_NAME_LENGTH];
    char value[MAX_COLOR_VALUE_LENGTH];
} Color;

Color hex_to_rgb(char *hex) {
    Color rgb;
    if (strlen(hex)!= 7) {
        printf("Invalid hex color code!\n");
        return rgb;
    }
    rgb.value[0] = hex[1];
    rgb.value[1] = hex[2];
    rgb.value[2] = hex[3];
    rgb.value[3] = hex[4];
    rgb.value[4] = hex[5];
    rgb.value[5] = hex[6];
    sprintf(rgb.name, "rgb(%d, %d, %d)", atoi(rgb.value), atoi(rgb.value + 2), atoi(rgb.value + 4));
    return rgb;
}

Color name_to_rgb(char *name) {
    Color rgb;
    if (strlen(name) > MAX_COLOR_NAME_LENGTH) {
        printf("Invalid color name!\n");
        return rgb;
    }
    strcpy(rgb.name, name);
    strcat(rgb.name, " => rgb(");
    strcat(rgb.name, "unknown");
    strcat(rgb.name, ")");
    return rgb;
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    Color color;
    file = fopen("colors.txt", "r");
    if (file == NULL) {
        printf("File not found!\n");
        return 1;
    }
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (line[0] == '#') {
            color = hex_to_rgb(line + 1);
            printf("Hex color code: %s\n", line);
            printf("RGB color code: %s\n\n", color.name);
        } else {
            color = name_to_rgb(line);
            printf("Color name: %s\n", line);
            printf("RGB color code: %s\n\n", color.name);
        }
    }
    fclose(file);
    return 0;
}