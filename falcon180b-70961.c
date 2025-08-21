//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>

int main(int argc, char *argv[]) {
    char hex[100000], input[100000];
    int i = 0, j = 0, len, count = 0;
    bool valid = true;

    printf("Enter a hexadecimal number: ");
    fgets(input, 100000, stdin);
    len = strlen(input);

    // Checking for invalid characters
    for (i = 0; i < len; i++) {
        if (!isxdigit(input[i])) {
            printf("Invalid input. Please enter a valid hexadecimal number.\n");
            return 0;
        }
    }

    // Converting hexadecimal to ASCII
    for (i = 0; i < len; i++) {
        if (isxdigit(input[i])) {
            if (isdigit(input[i])) {
                hex[j] = input[i] - '0';
            } else if (isalpha(input[i])) {
                if (isupper(input[i])) {
                    hex[j] = input[i] - 'A' + 10;
                } else {
                    hex[j] = input[i] - 'a' + 10;
                }
            }
            j++;
        }
    }

    // Checking for empty input
    if (j == 0) {
        printf("Empty input. Please enter a valid hexadecimal number.\n");
        return 0;
    }

    // Printing the result
    printf("Hexadecimal number: ");
    for (i = 0; i < j; i++) {
        printf("%c", hex[i]);
    }
    printf("\n");

    return 0;
}