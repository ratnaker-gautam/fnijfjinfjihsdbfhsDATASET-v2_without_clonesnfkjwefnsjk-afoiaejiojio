//MISTRAL-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 50
#define HEX_TO_DECIMAL(x) (16 * (islower(x) ? x - 'a' + 10 : x - '0'))

void print_hex_number(unsigned long long num) {
    static char hex_digits[17] = {"0123456789ABCDEF"};
    char hex[64];
    int i = 0;

    do {
        hex[i++] = hex_digits[num % 16];
        num /= 16;
    } while (num);

    for (int j = i - 1; j >= 0; --j)
        putchar(hex[j]);
}

int main() {
    char input[MAX_INPUT_SIZE];
    unsigned long long number;

    printf("Satisfied Hexadecimal Converter v1.0\n");
    printf("------------------------------------\n");

    fgets(input, MAX_INPUT_SIZE, stdin);

    // Remove newline character from the input buffer
    input[strcspn(input, "\n")] = '\0';

    // Check if the input is a valid hexadecimal number
    for (int i = 0; input[i]; ++i) {
        if (!(isxdigit(input[i]) || input[i] == ' ')) {
            printf("Error: Invalid hexadecimal number.\n");
            return 1;
        }
    }

    number = 0;
    for (int i = 0; input[i]; ++i) {
        number = number * 16 + HEX_TO_DECIMAL(tolower(input[i]));
    }

    print_hex_number(number);
    putchar('\n');

    return 0;
}