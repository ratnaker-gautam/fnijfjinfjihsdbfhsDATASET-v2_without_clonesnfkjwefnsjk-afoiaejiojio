//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_INPUT_SIZE 1000
#define MAX_OUTPUT_SIZE (MAX_INPUT_SIZE * 3)

int main(int argc, char *argv[]) {
    char input[MAX_INPUT_SIZE];
    char output[MAX_OUTPUT_SIZE];
    int input_size = 0, output_size = 0;
    int hex_digit_count = 0;
    int i, j;
    int is_hex = 1;

    printf("Enter a hexadecimal number to convert to ASCII: ");
    fgets(input, MAX_INPUT_SIZE, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Check if input is valid hexadecimal
    for (i = 0; i < strlen(input); i++) {
        if (!isxdigit(input[i])) {
            is_hex = 0;
            break;
        }
    }

    if (!is_hex) {
        printf("Invalid hexadecimal number\n");
        return 1;
    }

    // Convert hexadecimal to ASCII
    for (i = 0; i < strlen(input); i++) {
        if (isxdigit(input[i])) {
            if (isdigit(input[i])) {
                output[output_size++] = input[i];
            } else {
                output[output_size++] = input[i] - 'A' + 10;
            }
        } else {
            output[output_size++] = '?';
        }
    }

    output[output_size] = '\0';
    printf("Hexadecimal number: %s\n", input);
    printf("ASCII representation: %s\n", output);

    return 0;
}