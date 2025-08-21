//Gemma-7B DATASET v1.0 Category: Binary Converter ; Style: genius
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 256

typedef struct BinaryConverter {
    int binary[MAX_BUFFER_SIZE];
    int size;
    char input_string[MAX_BUFFER_SIZE];
    int input_string_size;
} BinaryConverter;

int main() {
    BinaryConverter converter;
    converter.size = 0;
    converter.input_string_size = 0;

    printf("Enter an binary number: ");
    fgets(converter.input_string, MAX_BUFFER_SIZE, stdin);

    converter.input_string_size = strlen(converter.input_string);

    if (converter.input_string_size > 0) {
        converter.size = convert_binary(converter);
    }

    if (converter.size > 0) {
        printf("The binary number is: ");
        print_binary(converter);
    } else {
        printf("Invalid input.\n");
    }

    return 0;
}

int convert_binary(BinaryConverter *converter) {
    int i, number, size = 0;

    for (i = converter->input_string_size - 1; i >= 0; i--) {
        number = converter->input_string[i] - '0';

        if (number >= 2) {
            return 0;
        }

        converter->binary[size] = number;
        size++;
    }

    converter->size = size;

    return size;
}

void print_binary(BinaryConverter *converter) {
    int i;

    for (i = converter->size - 1; i >= 0; i--) {
        printf("%d ", converter->binary[i]);
    }

    printf("\n");
}