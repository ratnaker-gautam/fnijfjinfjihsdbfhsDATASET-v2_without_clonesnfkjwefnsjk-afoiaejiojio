//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

#define MAX_NUM_LENGTH 1000
#define MAX_HEX_LENGTH (MAX_NUM_LENGTH * 2)

char *hex_chars = "0123456789ABCDEF";

bool is_hex_char(char c) {
    return strchr(hex_chars, c)!= NULL;
}

int hex_to_dec(char *hex) {
    int dec = 0;
    int base = 1;
    int len = strlen(hex);
    for (int i = len - 1; i >= 0; i--) {
        if (is_hex_char(hex[i])) {
            int num = hex[i] - '0';
            if (num > 9) {
                num = hex[i] - 'A' + 10;
            }
            dec += num * base;
            base *= 16;
        } else {
            printf("Invalid hex character '%c' found.\n", hex[i]);
            exit(1);
        }
    }
    return dec;
}

void dec_to_hex(int dec, char *hex) {
    sprintf(hex, "%X", dec);
}

int main() {
    char num_str[MAX_NUM_LENGTH];
    char hex_str[MAX_HEX_LENGTH];

    printf("Enter a decimal number: ");
    fgets(num_str, MAX_NUM_LENGTH, stdin);
    int num = atoi(num_str);

    dec_to_hex(num, hex_str);

    printf("Decimal number: %s\n", num_str);
    printf("Hexadecimal number: %s\n", hex_str);

    return 0;
}