//MISTRAL-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <limits.h>

#define MAX_LENGTH 256

void print_hex(unsigned char hex) {
    if (hex > 9)
        printf("%c", hex + 'A' - 10);
    else
        printf("%d", hex);
}

bool is_hexadecimal(const char *str) {
    size_t len = strlen(str);
    if (len > MAX_LENGTH)
        return false;

    for (size_t i = 0; str[i]; ++i) {
        if (isdigit(str[i]) || (str[i] >= 'A' && str[i] <= 'F'))
            continue;
        return false;
    }

    return true;
}

unsigned int hex_string_to_unsigned_int(const char *str) {
    unsigned int result = 0;
    size_t len = strlen(str);

    for (size_t i = 0; str[i] && i < len; ++i) {
        unsigned int digit = str[i];

        if (isdigit(digit))
            digit -= '0';
        else
            digit = digit - 'A' + 10;

        if (result > UCHAR_MAX) {
            fprintf(stderr, "Error: The hexadecimal number is too large.\n");
            exit(EXIT_FAILURE);
        }

        result = result * 16 + digit;
    }

    return result;
}

int main() {
    char hex_str[MAX_LENGTH];
    unsigned int decimal;

    printf("Enter a hexadecimal number: ");
    fgets(hex_str, MAX_LENGTH, stdin);
    hex_str[strcspn(hex_str, "\n")] = '\0';

    if (!is_hexadecimal(hex_str)) {
        printf("Error: Invalid hexadecimal number.\n");
        exit(EXIT_FAILURE);
    }

    decimal = hex_string_to_unsigned_int(hex_str);
    printf("Decimal representation of the given hexadecimal number: %u\n", decimal);

    return EXIT_SUCCESS;
}