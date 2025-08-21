//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: accurate
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

#define BINARY_BASE 2
#define MAX_DIGITS 32

struct binary_number {
    uint32_t digits[MAX_DIGITS];
    size_t length;
};

bool is_binary(const char *str) {
    for (size_t i = 0; i < strlen(str); i++) {
        if (str[i] < '0' || str[i] > '1') {
            return false;
        }
    }
    return true;
}

void parse_binary(const char *str, struct binary_number *num) {
    size_t i = 0;
    while (str[i] == '0' || str[i] == '1') {
        num->digits[i++] = str[i] - '0';
        if (i == MAX_DIGITS) {
            break;
        }
    }
    num->length = i;
}

void print_binary(const struct binary_number *num) {
    for (size_t i = 0; i < num->length; i++) {
        printf("%02x", num->digits[i]);
    }
}

int main() {
    struct binary_number num;
    char input[100];

    // Example usage:
    printf("Enter a binary string (max 32 digits): ");
    fgets(input, sizeof(input), stdin);
    parse_binary(input, &num);
    print_binary(&num);

    // Example usage:
    num.length = 8;
    num.digits[0] = 1;
    num.digits[1] = 0;
    num.digits[2] = 1;
    num.digits[3] = 1;
    num.digits[4] = 0;
    num.digits[5] = 1;
    num.digits[6] = 1;
    num.digits[7] = 0;
    print_binary(&num);

    return 0;
}