//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <math.h>

#define MAX_INT_LEN 32
#define MAX_BIN_LEN (MAX_INT_LEN * 8 + 1)

int is_binary(const char *str) {
    while (*str) {
        if (*str!= '0' && *str!= '1') {
            return 0;
        }
        str++;
    }
    return 1;
}

int is_decimal(const char *str) {
    while (*str) {
        if (!isdigit(*str)) {
            return 0;
        }
        str++;
    }
    return 1;
}

int is_octal(const char *str) {
    while (*str) {
        if (!isdigit(*str) && *str!= '7') {
            return 0;
        }
        str++;
    }
    return 1;
}

int is_hex(const char *str) {
    while (*str) {
        if (!isxdigit(*str)) {
            return 0;
        }
        str++;
    }
    return 1;
}

int is_valid_input(const char *str) {
    if (is_binary(str)) {
        return 1;
    }
    if (is_decimal(str)) {
        return 2;
    }
    if (is_octal(str)) {
        return 3;
    }
    if (is_hex(str)) {
        return 4;
    }
    return 0;
}

int main() {
    char input[MAX_INT_LEN];
    printf("Enter a number: ");
    fgets(input, MAX_INT_LEN, stdin);
    input[strcspn(input, "\n")] = '\0';
    int input_type = is_valid_input(input);

    if (input_type == 0) {
        printf("Invalid input. Please enter a valid binary number.\n");
        return 1;
    }

    char output[MAX_BIN_LEN];
    sprintf(output, "%b", input);

    printf("Binary: %s\n", output);
    return 0;
}