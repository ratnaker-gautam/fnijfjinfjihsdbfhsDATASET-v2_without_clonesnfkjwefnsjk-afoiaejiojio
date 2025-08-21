//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <limits.h>

#define MAX_LINE_LENGTH 1000

// Function to check if a string is a valid hex number
bool is_hex_number(const char *str) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        char c = tolower(str[i]);
        if (!isxdigit(c)) {
            return false;
        }
    }
    return true;
}

// Function to convert a hex string to decimal
int hex_to_dec(const char *hex_str) {
    int dec_val = 0;
    int len = strlen(hex_str);
    for (int i = 0; i < len; i++) {
        char c = hex_str[i];
        if (isdigit(c)) {
            dec_val = dec_val * 16 + c - '0';
        } else {
            dec_val = dec_val * 16 + tolower(c) - 'a' + 10;
        }
    }
    return dec_val;
}

int main() {
    char input_line[MAX_LINE_LENGTH];
    char hex_str[MAX_LINE_LENGTH];
    int dec_val;

    printf("Enter a hexadecimal number:\n");
    fgets(input_line, MAX_LINE_LENGTH, stdin);

    // Remove newline character from input
    input_line[strcspn(input_line, "\n")] = '\0';

    // Copy input to hex string and remove any spaces
    strcpy(hex_str, input_line);
    char *ptr = strtok(hex_str, " ");
    while (ptr!= NULL) {
        strcat(hex_str, ptr);
        strcat(hex_str, " ");
        ptr = strtok(NULL, " ");
    }

    // Convert hex string to decimal
    if (is_hex_number(hex_str)) {
        dec_val = hex_to_dec(hex_str);
        printf("Decimal value: %d\n", dec_val);
    } else {
        printf("Invalid hexadecimal number\n");
    }

    return 0;
}