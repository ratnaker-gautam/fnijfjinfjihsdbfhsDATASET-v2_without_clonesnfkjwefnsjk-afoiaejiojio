//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_HEX_LENGTH 32

// Function to convert a string of hexadecimal characters to an integer
long int hex_to_int(char *hex_str) {
    long int result = 0;
    int i = 0;
    while (hex_str[i]!= '\0') {
        char c = tolower(hex_str[i]);
        if (c >= '0' && c <= '9') {
            result = result * 16 + c - '0';
        } else if (c >= 'a' && c <= 'f') {
            result = result * 16 + c - 'a' + 10;
        } else {
            printf("Error: Invalid hexadecimal character '%c' in input string.\n", c);
            exit(1);
        }
        i++;
    }
    return result;
}

// Function to convert an integer to a string of hexadecimal characters
void int_to_hex(long int num, char *hex_str) {
    int i = 0;
    while (num!= 0) {
        char c = (num % 16) + (num % 16 >= 10? 'a' : '0');
        hex_str[i++] = c;
        num /= 16;
    }
    hex_str[i] = '\0';
    reverse(hex_str);
}

// Function to reverse the characters in a string
void reverse(char *str) {
    int i = 0;
    int j = strlen(str) - 1;
    while (i < j) {
        char c = str[i];
        str[i] = str[j];
        str[j] = c;
        i++;
        j--;
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <hexadecimal_string> <decimal_string>\n", argv[0]);
        exit(1);
    }

    char hex_str[MAX_HEX_LENGTH + 1] = { 0 };
    strncpy(hex_str, argv[1], MAX_HEX_LENGTH);

    long int hex_num = hex_to_int(hex_str);
    sprintf(argv[2], "%ld", hex_num);

    printf("Hexadecimal string: %s\n", hex_str);
    printf("Decimal string: %s\n", argv[2]);

    return 0;
}