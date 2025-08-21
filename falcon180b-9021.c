//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_HEX_LENGTH 32

int main() {
    char input[MAX_HEX_LENGTH];
    char hex[MAX_HEX_LENGTH];
    int i, j, len;

    printf("Enter a hexadecimal number: ");
    fgets(input, MAX_HEX_LENGTH, stdin);
    len = strlen(input);

    // Remove leading/trailing spaces
    for (i = 0; i < len; i++) {
        if (isspace(input[i])) {
            if (i == 0)
                continue;
            if (i == len - 1)
                break;
            memmove(&input[i], &input[i + 1], len - i - 1);
            len--;
        }
    }

    // Check if input is a valid hexadecimal number
    if (len == 0) {
        printf("Error: Input is empty.\n");
        return 1;
    }

    for (i = 0; i < len; i++) {
        if (!isxdigit(input[i])) {
            printf("Error: Input is not a valid hexadecimal number.\n");
            return 1;
        }
    }

    // Convert hexadecimal number to uppercase
    for (i = 0; i < len; i++) {
        if (isdigit(input[i])) {
            hex[i] = input[i] + 'A' - '0';
        } else {
            hex[i] = input[i];
        }
    }

    printf("Hexadecimal representation: %s\n", hex);

    return 0;
}