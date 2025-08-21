//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: Donald Knuth
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_HEX_LENGTH 100

int main(int argc, char *argv[]) {
    char hex_str[MAX_HEX_LENGTH];
    char *ptr;
    int num_chars = 0;
    int i, j;
    int decimal_num = 0;
    int hex_digit = 0;
    int binary_digit = 0;
    int bin_num = 0;
    int bin_digit = 0;
    int bin_num_len = 0;

    printf("Enter a hexadecimal number: ");
    fgets(hex_str, MAX_HEX_LENGTH, stdin);
    num_chars = strlen(hex_str);

    for (i = 0; i < num_chars; i++) {
        if (!isxdigit(hex_str[i])) {
            printf("Invalid hexadecimal input.\n");
            return 1;
        }
    }

    for (i = 0, j = num_chars - 1; i < num_chars; i++, j--) {
        if (isdigit(hex_str[i])) {
            decimal_num += hex_str[i] - '0';
        } else {
            hex_digit = toupper(hex_str[i]);
            if (hex_digit >= 'A' && hex_digit <= 'F') {
                decimal_num += hex_digit - 'A' + 10;
            } else {
                printf("Invalid hexadecimal input.\n");
                return 1;
            }
        }
    }

    binary_digit = decimal_num % 2;
    bin_num = 0;
    bin_num_len = 0;

    while (decimal_num > 0) {
        bin_digit = decimal_num % 10;
        bin_num_len++;
        bin_num += bin_digit * pow(2, bin_num_len - 1);
        decimal_num /= 10;
    }

    printf("Decimal: %d\n", bin_num);
    printf("Binary: ");

    for (i = bin_num_len - 1; i >= 0; i--) {
        binary_digit = bin_num % 2;
        printf("%d", binary_digit);
        bin_num /= 2;
    }

    printf("\n");

    return 0;
}