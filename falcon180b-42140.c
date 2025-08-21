//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_CODES 100

struct ColorCode {
    char name[20];
    int value;
};

void addColorCode(struct ColorCode *colorCodes, int count, char *name, int value) {
    if(count >= MAX_COLOR_CODES) {
        printf("Error: Maximum number of color codes reached!\n");
        exit(1);
    }

    strcpy(colorCodes[count].name, name);
    colorCodes[count].value = value;
    count++;
}

int main() {
    FILE *inputFile;
    char line[100];
    char *token;
    int count = 0;
    struct ColorCode colorCodes[MAX_COLOR_CODES];

    inputFile = fopen("color_codes.txt", "r");

    if(inputFile == NULL) {
        printf("Error: File not found!\n");
        exit(1);
    }

    while(fgets(line, 100, inputFile)!= NULL) {
        token = strtok(line, ",");

        while(token!= NULL) {
            addColorCode(colorCodes, count, token, 0);
            token = strtok(NULL, ",");
        }

        count++;
    }

    fclose(inputFile);

    printf("Enter a color code to convert:\n");
    scanf("%s", line);

    token = strtok(line, ",");

    while(token!= NULL) {
        for(int i=0; i<count; i++) {
            if(strcmp(colorCodes[i].name, token) == 0) {
                printf("%s = %d\n", colorCodes[i].name, colorCodes[i].value);
                break;
            }
        }

        token = strtok(NULL, ",");
    }

    return 0;
}