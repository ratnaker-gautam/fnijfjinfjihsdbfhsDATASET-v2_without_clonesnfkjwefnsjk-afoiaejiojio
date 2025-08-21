//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_HEX_LEN 1000

int is_hex(char c);

void print_hex(char* hex);

int main() {
    char hex[MAX_HEX_LEN];
    char input[MAX_HEX_LEN];
    int i = 0;

    printf("Enter a hexadecimal number:\n");
    fgets(input, MAX_HEX_LEN, stdin);

    for (i = 0; input[i]!= '\0'; i++) {
        if (!is_hex(input[i])) {
            printf("Invalid character found in input.\n");
            return 1;
        }
    }

    strcpy(hex, input);
    printf("Hexadecimal number: ");
    print_hex(hex);

    return 0;
}

int is_hex(char c) {
    if (c >= '0' && c <= '9') {
        return 1;
    } else if (c >= 'A' && c <= 'F') {
        return 1;
    } else if (c >= 'a' && c <= 'f') {
        return 1;
    } else {
        return 0;
    }
}

void print_hex(char* hex) {
    int i = 0;
    while (hex[i]!= '\0') {
        printf("%c", hex[i]);
        i++;
    }
    printf("\n");
}