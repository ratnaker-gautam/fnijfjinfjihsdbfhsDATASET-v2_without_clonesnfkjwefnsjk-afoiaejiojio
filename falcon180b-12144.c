//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1000
#define MAX_NUM_SIZE 32

typedef struct {
    char *binary;
    char *octal;
    char *hexadecimal;
} NumberSystem;

NumberSystem convert(int num, char system) {
    NumberSystem result;
    char binary[MAX_NUM_SIZE];
    char octal[MAX_NUM_SIZE];
    char hexadecimal[MAX_NUM_SIZE];

    sprintf(binary, "%d", num);
    result.binary = strdup(binary);

    sprintf(octal, "%o", num);
    result.octal = strdup(octal);

    sprintf(hexadecimal, "%x", num);
    result.hexadecimal = strdup(hexadecimal);

    return result;
}

int main() {
    FILE *file;
    char line[MAX_LINE_SIZE];
    char *token;
    int num;
    char system;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        token = strtok(line, " ");

        while (token!= NULL) {
            num = atoi(token);
            system = toupper(token[strlen(token) - 1]);

            NumberSystem result = convert(num, system);

            printf("Input: %s\n", token);
            printf("Binary: %s\n", result.binary);
            printf("Octal: %s\n", result.octal);
            printf("Hexadecimal: %s\n", result.hexadecimal);
            printf("\n");

            token = strtok(NULL, " ");
        }
    }

    fclose(file);

    return 0;
}