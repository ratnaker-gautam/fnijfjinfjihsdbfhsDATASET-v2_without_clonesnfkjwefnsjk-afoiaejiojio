//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define HEX_DIGITS "0123456789ABCDEF"
#define HEX_DIGITS_LENGTH 16

int main() {
    char input_buffer[MAX_LINE_LENGTH];
    char hex_buffer[MAX_LINE_LENGTH];
    int input_length;
    int hex_length;

    printf("Welcome to the post-apocalyptic hexadecimal converter!\n");
    printf("Enter a string to convert to hexadecimal:\n");

    if (fgets(input_buffer, MAX_LINE_LENGTH, stdin) == NULL) {
        printf("Error: Input too long.\n");
        return 1;
    }

    input_length = strlen(input_buffer);

    if (input_length == 0) {
        printf("Error: Input string is empty.\n");
        return 1;
    }

    hex_length = input_length * 2;
    if (hex_length >= MAX_LINE_LENGTH) {
        printf("Error: Output too long.\n");
        return 1;
    }

    hex_buffer[0] = '\0';

    for (int i = 0; i < input_length; i++) {
        char c = tolower(input_buffer[i]);
        if (isxdigit(c)) {
            sprintf(hex_buffer + (i * 2), "%02X", (unsigned char) c);
        } else {
            sprintf(hex_buffer + (i * 2), "\\x%02X", (unsigned char) c);
        }
    }

    printf("Hexadecimal representation:\n%s\n", hex_buffer);

    return 0;
}