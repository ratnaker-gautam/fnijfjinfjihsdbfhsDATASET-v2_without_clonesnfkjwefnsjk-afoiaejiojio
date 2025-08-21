//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_HEX_LEN 1000
#define MAX_BIN_LEN (MAX_HEX_LEN * 4)

int main(int argc, char **argv) {
    char hex_str[MAX_HEX_LEN];
    char bin_str[MAX_BIN_LEN];
    int hex_len, bin_len;

    // Get input string from user
    printf("Enter a hexadecimal string: ");
    fgets(hex_str, MAX_HEX_LEN, stdin);

    // Remove newline character from input string
    hex_str[strcspn(hex_str, "\n")] = '\0';

    // Convert hexadecimal to binary
    hex_len = strlen(hex_str);
    bin_len = hex_len * 4;
    for (int i = 0; i < hex_len; i++) {
        char hex_char = tolower(hex_str[i]);
        if (!isxdigit(hex_char)) {
            printf("Invalid hexadecimal character: %c\n", hex_char);
            return 1;
        }
        char binary_char = 0;
        if (hex_char >= '0' && hex_char <= '9') {
            binary_char = hex_char - '0';
        } else if (hex_char >= 'a' && hex_char <= 'f') {
            binary_char = hex_char - 'a' + 10;
        } else {
            printf("Invalid hexadecimal character: %c\n", hex_char);
            return 1;
        }
        bin_str[i * 4] = binary_char >> 2;
        bin_str[(i * 4) + 1] = (binary_char & 0x03) << 4;
    }

    // Print binary string
    printf("Binary: ");
    for (int i = 0; i < bin_len; i++) {
        printf("%c", bin_str[i]);
    }
    printf("\n");

    return 0;
}