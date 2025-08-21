//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 100

int main() {
    char input[MAX_INPUT_SIZE];
    char hex_output[MAX_INPUT_SIZE * 2 + 1];
    int i, j, num_chars;
    int is_hexadecimal = 0;

    // Get input from user
    printf("Enter a string to convert to hexadecimal: ");
    fgets(input, MAX_INPUT_SIZE, stdin);
    num_chars = strlen(input);

    // Convert input to uppercase
    for (i = 0; i < num_chars; i++) {
        input[i] = toupper(input[i]);
    }

    // Check if input is already in hexadecimal format
    for (i = 0; i < num_chars; i++) {
        if (!isxdigit(input[i])) {
            is_hexadecimal = 1;
            break;
        }
    }

    // Convert input to hexadecimal
    if (is_hexadecimal) {
        for (i = 0, j = 0; i < num_chars; i++) {
            if (isxdigit(input[i])) {
                sprintf(&hex_output[j], "%02X", input[i]);
                j += 2;
            }
        }
    } else {
        for (i = 0, j = 0; i < num_chars; i++) {
            sprintf(&hex_output[j], "%02X", input[i]);
            j += 2;
        }
    }

    // Print hexadecimal output
    printf("Hexadecimal representation: %s\n", hex_output);

    return 0;
}