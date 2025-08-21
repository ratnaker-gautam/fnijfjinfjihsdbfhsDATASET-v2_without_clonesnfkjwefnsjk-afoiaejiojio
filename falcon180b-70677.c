//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE 1000
#define MAX_COLOR_NAMES 10

typedef struct {
    char name[MAX_LINE];
    int value;
} Color;

int main() {
    FILE *file;
    char line[MAX_LINE];
    char *token;
    int count = 0;
    Color colors[MAX_COLOR_NAMES];

    file = fopen("colors.txt", "r");

    if (file == NULL) {
        printf("Error: Unable to open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE, file)!= NULL) {
        token = strtok(line, ",");

        while (token!= NULL) {
            if (count >= MAX_COLOR_NAMES) {
                printf("Error: Too many color names.\n");
                exit(1);
            }

            strcpy(colors[count].name, token);
            count++;

            token = strtok(NULL, ",");
        }
    }

    fclose(file);

    printf("Enter a color name: ");
    scanf("%s", line);

    token = strtok(line, " ");

    while (token!= NULL) {
        for (int i = 0; i < count; i++) {
            if (strcmp(token, colors[i].name) == 0) {
                printf("%s\n", colors[i].name);
                printf("Value: %d\n", colors[i].value);
                exit(0);
            }
        }

        token = strtok(NULL, " ");
    }

    printf("Color not found.\n");
    exit(1);
}