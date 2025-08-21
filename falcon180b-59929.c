//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <stdbool.h>

#define MAX_HEX_DIGITS (INT_MAX / 4) + 1

// Function to convert a string of hexadecimal digits to an integer
unsigned long long int hex_to_int(const char *hex) {
    unsigned long long int result = 0;
    size_t i;
    for (i = 0; i < strlen(hex); i++) {
        char c = tolower(hex[i]);
        if (c >= '0' && c <= '9') {
            result = (result << 4) + (c - '0');
        } else if (c >= 'a' && c <= 'f') {
            result = (result << 4) + (c - 'a' + 10);
        } else {
            return 0; // Invalid hexadecimal character
        }
    }
    return result;
}

// Function to convert an integer to a string of hexadecimal digits
char *int_to_hex(unsigned long long int value, char *buffer, size_t buffer_size) {
    const char hex_digits[] = "0123456789abcdef";
    char *ptr = buffer + buffer_size - 1;
    *ptr = '\0';
    while (value!= 0 && buffer < ptr) {
        *--ptr = hex_digits[value % 16];
        value /= 16;
    }
    return ptr;
}

int main() {
    char input_buffer[MAX_HEX_DIGITS + 1];
    printf("Enter a hexadecimal number: ");
    fgets(input_buffer, sizeof(input_buffer), stdin);
    input_buffer[strcspn(input_buffer, "\n")] = '\0'; // Remove newline character
    unsigned long long int hex_value = hex_to_int(input_buffer);
    if (hex_value == 0) {
        printf("Invalid hexadecimal number.\n");
        return 1;
    }
    char output_buffer[MAX_HEX_DIGITS + 1];
    int_to_hex(hex_value, output_buffer, sizeof(output_buffer));
    printf("Decimal equivalent: %s\n", output_buffer);
    return 0;
}