//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_COLOR_NAMES 1000
#define MAX_COLOR_CODE_LENGTH 7

struct Color {
    char name[MAX_COLOR_CODE_LENGTH];
    char code[MAX_COLOR_CODE_LENGTH];
};

void generateRandomColorCode(char* code) {
    const char hexChars[] = "0123456789ABCDEF";
    for (int i = 0; i < MAX_COLOR_CODE_LENGTH; i++) {
        code[i] = hexChars[rand() % 16];
    }
    code[MAX_COLOR_CODE_LENGTH - 1] = '\0';
}

int main() {
    srand(time(NULL));

    struct Color colors[MAX_COLOR_NAMES];
    int numColors = 0;

    FILE* inputFile = fopen("colors.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    char line[MAX_COLOR_CODE_LENGTH];
    while (fgets(line, MAX_COLOR_CODE_LENGTH, inputFile)!= NULL) {
        if (numColors >= MAX_COLOR_NAMES) {
            printf("Error: Too many color names in input file.\n");
            fclose(inputFile);
            return 1;
        }

        int codeLength = strlen(line);
        if (codeLength!= MAX_COLOR_CODE_LENGTH || line[0]!= '#') {
            printf("Error: Invalid color code in input file.\n");
            fclose(inputFile);
            return 1;
        }

        strcpy(colors[numColors].name, &line[1]);
        strcpy(colors[numColors].code, line);
        numColors++;
    }

    fclose(inputFile);

    printf("Enter a color name: ");
    char colorName[MAX_COLOR_CODE_LENGTH];
    fgets(colorName, MAX_COLOR_CODE_LENGTH, stdin);

    int colorIndex = -1;
    for (int i = 0; i < numColors; i++) {
        if (strcmp(colors[i].name, colorName) == 0) {
            colorIndex = i;
            break;
        }
    }

    if (colorIndex == -1) {
        printf("Error: Color not found in list.\n");
        return 1;
    }

    printf("Enter the number of random color codes to generate: ");
    int numRandomCodes;
    scanf("%d", &numRandomCodes);

    for (int i = 0; i < numRandomCodes; i++) {
        char randomCode[MAX_COLOR_CODE_LENGTH];
        generateRandomColorCode(randomCode);
        printf("%s\n", randomCode);
    }

    return 0;
}