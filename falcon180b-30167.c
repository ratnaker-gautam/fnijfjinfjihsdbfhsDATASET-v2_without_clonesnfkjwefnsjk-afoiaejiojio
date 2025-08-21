//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>

#define MAX_INPUT_SIZE 1000
#define MAX_OUTPUT_SIZE (MAX_INPUT_SIZE * 8)

typedef struct {
    char input[MAX_INPUT_SIZE];
    char output[MAX_OUTPUT_SIZE];
} BinaryConverter;

void initialize(BinaryConverter *converter) {
    memset(converter->input, 0, MAX_INPUT_SIZE);
    memset(converter->output, 0, MAX_OUTPUT_SIZE);
}

void addChar(BinaryConverter *converter, char c) {
    strncat(converter->input, &c, 1);
}

void convert(BinaryConverter *converter) {
    int inputSize = strlen(converter->input);
    if (inputSize == 0) {
        strcpy(converter->output, "0");
        return;
    }
    int outputSize = inputSize * 8;
    int i = 0;
    for (i = 0; i < inputSize; i++) {
        char c = toupper(converter->input[i]);
        if (c >= 'A' && c <= 'F') {
            converter->output[i * 8] = (c - 'A' + 10) % 16 + '0';
        } else if (c >= '0' && c <= '9') {
            converter->output[i * 8] = c + '0';
        } else {
            printf("Invalid input: %c\n", c);
            exit(1);
        }
    }
    converter->output[outputSize - 1] = '\0';
}

void print(BinaryConverter *converter) {
    printf("Input: %s\n", converter->input);
    printf("Output: %s\n", converter->output);
}

int main() {
    BinaryConverter converter;
    initialize(&converter);
    char input[MAX_INPUT_SIZE];
    char c;
    int i = 0;
    while ((c = getchar())!= '\n') {
        if (i == MAX_INPUT_SIZE - 1) {
            printf("Input too long.\n");
            exit(1);
        }
        input[i] = c;
        addChar(&converter, c);
        i++;
    }
    input[i] = '\0';
    strcpy(converter.input, input);
    convert(&converter);
    print(&converter);
    return 0;
}