//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: Ada Lovelace
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1000

void print_hex_table() {
    printf("0123456789ABCDEF\n");
}

int is_hex(char c) {
    if (isdigit(c)) {
        return 1;
    } else if (c >= 'a' && c <= 'f') {
        return 1;
    } else if (c >= 'A' && c <= 'F') {
        return 1;
    }
    return 0;
}

int main() {
    char hex_string[MAX_LINE_SIZE];
    char ascii_string[MAX_LINE_SIZE];
    int i, j;
    int hex_count = 0;
    int ascii_count = 0;
    int hex_num;

    printf("Enter a hexadecimal string:\n");
    fgets(hex_string, MAX_LINE_SIZE, stdin);

    printf("Hexadecimal string: %s\n", hex_string);

    for (i = 0; i < strlen(hex_string); i++) {
        if (is_hex(hex_string[i])) {
            hex_count++;
        } else {
            printf("Invalid hexadecimal character '%c'\n", hex_string[i]);
            exit(1);
        }
    }

    if (hex_count % 2!= 0) {
        printf("Hexadecimal string must contain an even number of characters.\n");
        exit(1);
    }

    for (i = 0; i < strlen(hex_string); i += 2) {
        ascii_string[ascii_count] = 0;
        hex_num = 0;
        if (isdigit(hex_string[i])) {
            hex_num = hex_string[i] - '0';
        } else {
            hex_num = toupper(hex_string[i]) - 'A' + 10;
        }
        if (isdigit(hex_string[i+1])) {
            hex_num = hex_num * 16 + hex_string[i+1] - '0';
        } else {
            hex_num = hex_num * 16 + toupper(hex_string[i+1]) - 'A' + 10;
        }
        ascii_string[ascii_count] = (char)hex_num;
        ascii_count++;
    }

    printf("ASCII string: %s\n", ascii_string);

    return 0;
}