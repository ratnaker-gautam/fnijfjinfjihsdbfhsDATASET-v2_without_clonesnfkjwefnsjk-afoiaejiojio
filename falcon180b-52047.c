//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_HEX_LENGTH 1000

int main() {
    char hex[MAX_HEX_LENGTH];
    char decimal[MAX_HEX_LENGTH];
    int i, j, len;
    int is_valid_hex = 1;

    // Get hexadecimal input from user
    printf("Enter a hexadecimal number: ");
    fgets(hex, MAX_HEX_LENGTH, stdin);

    // Check if input is valid hexadecimal
    for (i = 0; i < strlen(hex); i++) {
        if (!isxdigit(hex[i])) {
            is_valid_hex = 0;
            break;
        }
    }

    // Convert hexadecimal to decimal
    if (is_valid_hex) {
        for (i = 0, j = 0; i < strlen(hex); i++) {
            if (isxdigit(hex[i])) {
                if (isdigit(hex[i])) {
                    decimal[j] = hex[i];
                } else if (isupper(hex[i])) {
                    decimal[j] = hex[i] - 'A' + 10;
                } else {
                    decimal[j] = hex[i] - 'a' + 10;
                }
                j++;
            }
        }
        decimal[j] = '\0';
        len = strlen(decimal);

        // Print decimal output
        printf("Decimal equivalent: %s\n", decimal);

        // Print binary output
        printf("Binary equivalent: ");
        for (i = 0; i < len; i++) {
            if (decimal[i] == '0') {
                printf("0000");
            } else if (decimal[i] == '1') {
                printf("0001");
            } else if (decimal[i] == '2') {
                printf("0010");
            } else if (decimal[i] == '3') {
                printf("0011");
            } else if (decimal[i] == '4') {
                printf("0100");
            } else if (decimal[i] == '5') {
                printf("0101");
            } else if (decimal[i] == '6') {
                printf("0110");
            } else if (decimal[i] == '7') {
                printf("0111");
            } else if (decimal[i] == '8') {
                printf("1000");
            } else if (decimal[i] == '9') {
                printf("1001");
            }
        }
        printf("\n");
    } else {
        printf("Invalid hexadecimal input.\n");
    }

    return 0;
}