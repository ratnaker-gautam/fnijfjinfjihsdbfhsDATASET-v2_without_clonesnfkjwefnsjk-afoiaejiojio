//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

int main() {
    char hex[1000];
    int i = 0;
    int j = 0;
    int len;
    int num;
    int is_hex;
    int is_binary;
    int is_decimal;
    int valid_input;

    printf("Enter a hexadecimal number: ");
    fgets(hex, 1000, stdin);
    len = strlen(hex) - 1;

    for (i = 0; i <= len; i++) {
        is_hex = isxdigit(hex[i]);
        is_binary = isxdigit(hex[i]);
        is_decimal = isdigit(hex[i]);

        if ((is_hex == 0) && (is_binary == 0) && (is_decimal == 0)) {
            printf("Invalid input. Please enter a valid hexadecimal number.\n");
            exit(0);
        }

        if (is_hex == 1) {
            if ((i == 0) && (hex[i] == '0')) {
                printf("Invalid input. Please enter a valid hexadecimal number.\n");
                exit(0);
            }

            if ((hex[i] >= '0') && (hex[i] <= '9')) {
                num = hex[i] - '0';
            } else if ((hex[i] >= 'A') && (hex[i] <= 'F')) {
                num = hex[i] - 'A' + 10;
            } else {
                printf("Invalid input. Please enter a valid hexadecimal number.\n");
                exit(0);
            }
        } else if (is_binary == 1) {
            num = hex[i] - '0';
        } else if (is_decimal == 1) {
            num = hex[i] - '0';
        } else {
            printf("Invalid input. Please enter a valid hexadecimal number.\n");
            exit(0);
        }

        if (i == 0) {
            if (num == 0) {
                printf("Invalid input. Please enter a valid hexadecimal number.\n");
                exit(0);
            }
        }

        if (num == 0) {
            printf("Invalid input. Please enter a valid hexadecimal number.\n");
            exit(0);
        }

        valid_input = 1;
    }

    if (valid_input == 1) {
        printf("Decimal equivalent: %d\n", atoi(hex));
    }

    return 0;
}