//GEMINI-pro DATASET v1.0 Category: Hexadecimal Converter ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>

// Function to convert a hexadecimal string to an integer
int hex_to_int(char *hex) {
    int i, len, val = 0;
    len = strlen(hex);
    for (i = len - 1; i >= 0; i--) {
        if (hex[i] >= '0' && hex[i] <= '9')
            val += (hex[i] - '0') * pow(16, len - i - 1);
        else if (hex[i] >= 'A' && hex[i] <= 'F')
            val += (hex[i] - 'A' + 10) * pow(16, len - i - 1);
        else if (hex[i] >= 'a' && hex[i] <= 'f')
            val += (hex[i] - 'a' + 10) * pow(16, len - i - 1);
    }
    return val;
}

// Function to convert an integer to a hexadecimal string
char *int_to_hex(int num) {
    int i, rem;
    char *hex = malloc(100);
    i = 0;
    while (num != 0) {
        rem = num % 16;
        if (rem < 10)
            hex[i++] = rem + '0';
        else
            hex[i++] = rem - 10 + 'A';
        num = num / 16;
    }
    hex[i] = '\0';
    return hex;
}

// Main function
int main() {
    char hex[] = "ABCDEF";
    int num = 0xABCDEF;

    // Convert hexadecimal string to integer
    printf("Hexadecimal string: %s\n", hex);
    printf("Integer: %d\n", hex_to_int(hex));

    // Convert integer to hexadecimal string
    printf("Integer: %d\n", num);
    printf("Hexadecimal string: %s\n", int_to_hex(num));

    return 0;
}