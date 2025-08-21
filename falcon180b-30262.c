//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int is_valid_hex(char c) {
    return (c >= '0' && c <= '9') || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f');
}

int is_valid_bin(char c) {
    return (c == '0' || c == '1');
}

int is_valid_oct(char c) {
    return (c >= '0' && c <= '7');
}

int hex_to_dec(char hex) {
    if (hex >= '0' && hex <= '9') {
        return hex - '0';
    } else if (hex >= 'A' && hex <= 'F') {
        return hex - 'A' + 10;
    } else if (hex >= 'a' && hex <= 'f') {
        return hex - 'a' + 10;
    } else {
        return -1;
    }
}

int main() {
    char input_str[100];
    int input_len;
    int i;
    printf("Enter a hexadecimal number: ");
    fgets(input_str, 100, stdin);
    input_len = strlen(input_str);
    if (input_len == 0) {
        printf("Error: Empty input\n");
        return 0;
    }
    for (i = 0; i < input_len; i++) {
        if (!is_valid_hex(input_str[i])) {
            printf("Error: Invalid hexadecimal character '%c'\n", input_str[i]);
            return 0;
        }
    }
    int dec = 0;
    for (i = input_len - 1; i >= 0; i--) {
        int digit = hex_to_dec(input_str[i]);
        if (digit == -1) {
            printf("Error: Invalid hexadecimal character '%c'\n", input_str[i]);
            return 0;
        }
        dec += digit * pow(16, input_len - i - 1);
    }
    printf("Decimal equivalent: %d\n", dec);
    return 0;
}