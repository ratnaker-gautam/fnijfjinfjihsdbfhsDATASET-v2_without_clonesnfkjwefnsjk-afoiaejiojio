//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TRUE 1
#define FALSE 0
#define MAX_COLOR_NAME_LENGTH 7
#define MAX_COLOR_CODE_LENGTH 7
#define MAX_COLOR_CODES 256

typedef struct {
    char name[MAX_COLOR_NAME_LENGTH + 1];
    char code[MAX_COLOR_CODE_LENGTH + 1];
} ColorCode;

int main() {
    ColorCode colorCodes[MAX_COLOR_CODES];
    int numColorCodes = 0;

    // Initialize color codes
    strcpy(colorCodes[numColorCodes].name, "black");
    strcpy(colorCodes[numColorCodes++].code, "000000");

    strcpy(colorCodes[numColorCodes].name, "white");
    strcpy(colorCodes[numColorCodes++].code, "FFFFFF");

    strcpy(colorCodes[numColorCodes].name, "red");
    strcpy(colorCodes[numColorCodes++].code, "FF0000");

    strcpy(colorCodes[numColorCodes].name, "green");
    strcpy(colorCodes[numColorCodes++].code, "00FF00");

    strcpy(colorCodes[numColorCodes].name, "blue");
    strcpy(colorCodes[numColorCodes++].code, "0000FF");

    // Read color code file
    FILE *fp = fopen("color_codes.txt", "r");
    if (fp == NULL) {
        printf("Error: Unable to open color_codes.txt\n");
        exit(1);
    }

    char line[100];
    while (fgets(line, 100, fp)!= NULL) {
        if (numColorCodes >= MAX_COLOR_CODES) {
            printf("Error: Maximum number of color codes reached\n");
            exit(1);
        }

        char *name = strtok(line, ",");
        char *codeStr = strtok(NULL, ",");

        if (name == NULL || codeStr == NULL) {
            printf("Error: Invalid color code format\n");
            exit(1);
        }

        strcpy(colorCodes[numColorCodes].name, name);
        strcpy(colorCodes[numColorCodes].code, codeStr);

        numColorCodes++;
    }

    fclose(fp);

    // Convert color codes
    char inputCode[MAX_COLOR_CODE_LENGTH + 1];
    printf("Enter a color code to convert: ");
    scanf("%s", inputCode);

    int i;
    for (i = 0; i < numColorCodes; i++) {
        if (strcmp(inputCode, colorCodes[i].code) == 0) {
            printf("Color name: %s\n", colorCodes[i].name);
            break;
        }
    }

    if (i == numColorCodes) {
        printf("Error: Invalid color code\n");
    }

    return 0;
}