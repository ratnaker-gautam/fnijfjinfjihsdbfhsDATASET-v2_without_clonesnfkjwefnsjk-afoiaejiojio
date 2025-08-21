//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_HEX_LENGTH 4096
#define HEX_CHARS "0123456789abcdefABCDEF"

int main() {
    char hex_str[MAX_HEX_LENGTH];
    char *ptr;
    int i, j, num_chars, is_hex;

    // Get input hex string from user
    printf("Enter a hexadecimal string: ");
    fgets(hex_str, MAX_HEX_LENGTH, stdin);
    num_chars = strlen(hex_str);
    is_hex = 1;

    // Validate input hex string
    for (i = 0; i < num_chars; i++) {
        if (!isxdigit(hex_str[i])) {
            is_hex = 0;
            break;
        }
    }

    if (!is_hex) {
        printf("Invalid hexadecimal string\n");
        return 1;
    }

    // Convert input hex string to binary
    for (i = 0, j = 0; i < num_chars; i += 2, j++) {
        if (i + 1 < num_chars && hex_str[i + 1] == '0') {
            hex_str[i] = tolower(hex_str[i]);
            if (hex_str[i] > '9') {
                hex_str[i] = HEX_CHARS[hex_str[i] - 'a' + 10];
            }
            ptr = strchr(HEX_CHARS, hex_str[i]);
            if (ptr == NULL) {
                printf("Invalid hexadecimal string\n");
                return 1;
            }
            hex_str[i] = ptr[0];
        } else {
            hex_str[i] = tolower(hex_str[i]);
            if (hex_str[i] > '9') {
                hex_str[i] = HEX_CHARS[hex_str[i] - 'a' + 10];
            }
            ptr = strchr(HEX_CHARS, hex_str[i]);
            if (ptr == NULL) {
                printf("Invalid hexadecimal string\n");
                return 1;
            }
            hex_str[i] = ptr[0];
        }
        if (j == MAX_HEX_LENGTH - 2) {
            printf("Hexadecimal string too long\n");
            return 1;
        }
    }

    printf("Binary string: ");
    for (i = 0; i < strlen(hex_str); i++) {
        printf("%c", hex_str[i]);
    }
    printf("\n");

    return 0;
}