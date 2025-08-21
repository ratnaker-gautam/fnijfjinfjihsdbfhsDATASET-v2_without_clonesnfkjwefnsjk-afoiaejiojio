//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_COLOR_NAME_LENGTH 20
#define MAX_COLOR_VALUE_LENGTH 7

typedef struct {
    char name[MAX_COLOR_NAME_LENGTH];
    char value[MAX_COLOR_VALUE_LENGTH];
} Color;

Color hexToRgb(char* hex) {
    Color rgb;
    int i;
    for (i = 0; i < 6; i++) {
        if (i == 0) {
            rgb.value[i] = hex[i];
        } else {
            rgb.value[i] = hex[i + 1];
        }
    }
    return rgb;
}

void printColor(Color color) {
    printf("Color Name: %s\n", color.name);
    printf("RGB Value: %s\n", color.value);
}

int main() {
    FILE* file;
    char line[MAX_LINE_LENGTH];
    char* hex;
    Color color;
    int i;

    file = fopen("colors.txt", "r");
    if (file == NULL) {
        printf("Error: Unable to open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        hex = strchr(line, '#');
        if (hex!= NULL) {
            *hex = '\0';
            hex++;
            color = hexToRgb(hex);
            printColor(color);
        }
    }

    fclose(file);
    return 0;
}