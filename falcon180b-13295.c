//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: mind-bending
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HEX_LENGTH 1000

int main() {
    char hex[MAX_HEX_LENGTH];
    char ascii[MAX_HEX_LENGTH];
    int i, j, len;
    int is_hex = 1;

    printf("Enter a hexadecimal number: ");
    fgets(hex, MAX_HEX_LENGTH, stdin);
    len = strlen(hex);

    // Remove leading/trailing whitespace
    for (i = 0; i < len; i++) {
        if (isspace(hex[i])) {
            if (i == 0) {
                i++;
            } else if (i == len - 1) {
                len--;
            } else {
                hex[i] = '\0';
                len--;
            }
        }
    }

    // Check if input is valid hexadecimal
    for (i = 0; i < len; i++) {
        if (!isxdigit(hex[i])) {
            is_hex = 0;
            break;
        }
    }

    if (is_hex) {
        // Convert hexadecimal to ASCII
        for (i = 0, j = 0; i < len; i += 2, j++) {
            sprintf(&ascii[j], "%c", (unsigned char)strtol(hex + i, NULL, 16));
        }
        ascii[j] = '\0';

        // Print ASCII representation
        printf("ASCII representation: %s\n", ascii);
    } else {
        printf("Invalid hexadecimal number.\n");
    }

    return 0;
}