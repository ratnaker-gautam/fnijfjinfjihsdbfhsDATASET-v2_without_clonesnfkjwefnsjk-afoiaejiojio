//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_NAMES 100
#define MAX_COLOR_CODES 100

typedef struct {
    char name[50];
    int code;
} Color;

Color colors[MAX_COLOR_NAMES];
int numColors = 0;

void loadColorNames() {
    FILE *fp;
    char filename[50] = "colors.txt";
    char line[100];
    int i = 0;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file!\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (i >= MAX_COLOR_NAMES) {
            printf("Error: too many color names!\n");
            exit(1);
        }
        strcpy(colors[i].name, line);
        colors[i].code = i;
        i++;
    }

    fclose(fp);
    numColors = i;
}

int getColorCode(char *name) {
    int i;

    for (i = 0; i < numColors; i++) {
        if (strcmp(colors[i].name, name) == 0) {
            return colors[i].code;
        }
    }

    printf("Error: color name not found!\n");
    exit(1);
}

int main() {
    loadColorNames();

    char input[100];
    while (1) {
        printf("Enter a color name or type 'exit' to quit: ");
        fgets(input, sizeof(input), stdin);

        if (strcmp(input, "exit") == 0) {
            break;
        }

        int code = getColorCode(input);
        printf("The code for %s is %d\n", input, code);
    }

    return 0;
}