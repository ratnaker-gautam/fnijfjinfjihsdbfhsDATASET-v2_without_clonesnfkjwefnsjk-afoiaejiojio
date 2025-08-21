//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_INPUT_SIZE 1000

bool is_hex(char c) {
    if (isdigit(c)) {
        return true;
    } else if (c >= 'A' && c <= 'F') {
        return true;
    } else if (c >= 'a' && c <= 'f') {
        return true;
    }
    return false;
}

int hex_to_dec(char hex) {
    if (isdigit(hex)) {
        return hex - '0';
    } else if (hex >= 'A' && hex <= 'F') {
        return hex - 'A' + 10;
    } else if (hex >= 'a' && hex <= 'f') {
        return hex - 'a' + 10;
    }
    return -1;
}

void hex_to_dec_str(char* hex_str, char* dec_str) {
    int hex_len = strlen(hex_str);
    int dec_len = hex_len * 2;
    dec_str[dec_len] = '\0';
    for (int i = 0; i < hex_len; i++) {
        int dec_val = hex_to_dec(hex_str[i]);
        if (dec_val == -1) {
            printf("Invalid hexadecimal character: %c\n", hex_str[i]);
            exit(1);
        }
        sprintf(&dec_str[i * 2], "%02X", dec_val);
    }
}

int main() {
    char hex_str[MAX_INPUT_SIZE];
    char dec_str[MAX_INPUT_SIZE * 2];

    printf("Enter a hexadecimal string: ");
    fgets(hex_str, MAX_INPUT_SIZE, stdin);
    hex_str[strcspn(hex_str, "\n")] = '\0';

    if (strlen(hex_str) == 0) {
        printf("Empty input string\n");
        return 1;
    }

    hex_to_dec_str(hex_str, dec_str);

    printf("Hexadecimal string: %s\n", hex_str);
    printf("Decimal string: %s\n", dec_str);

    return 0;
}