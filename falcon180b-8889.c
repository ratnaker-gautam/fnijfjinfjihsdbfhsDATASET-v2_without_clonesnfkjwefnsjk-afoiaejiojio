//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: Donald Knuth
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_INPUT_SIZE 100
#define MAX_OUTPUT_SIZE (MAX_INPUT_SIZE * 3)

int main(int argc, char *argv[]) {
    char input[MAX_INPUT_SIZE] = {0};
    char output[MAX_OUTPUT_SIZE] = {0};
    int input_size, output_size;

    printf("Enter a hexadecimal number: ");
    fgets(input, MAX_INPUT_SIZE, stdin);
    input_size = strlen(input);

    if (input_size == 0) {
        printf("Error: Empty input.\n");
        return 1;
    }

    for (int i = 0; i < input_size; i++) {
        if (!isxdigit(input[i])) {
            printf("Error: Invalid hexadecimal character at position %d.\n", i);
            return 1;
        }
    }

    output_size = hex_to_dec(input, output);

    printf("Decimal equivalent: %s\n", output);

    return 0;
}

int hex_to_dec(char *hex, char *dec) {
    int hex_size = strlen(hex);
    int dec_size = hex_size * 3;
    int i, j;

    for (i = 0, j = 0; i < hex_size; i++) {
        char c = tolower(hex[i]);
        if (isdigit(c)) {
            dec[j++] = c;
        } else {
            int n = 0;
            if (c >= 'a' && c <= 'f') {
                n = c - 'a' + 10;
            } else if (c >= 'A' && c <= 'F') {
                n = c - 'A' + 10;
            } else {
                printf("Error: Invalid hexadecimal character at position %d.\n", i);
                return 0;
            }
            dec[j++] = n + '0';
        }
    }

    dec[j] = '\0';
    return j;
}