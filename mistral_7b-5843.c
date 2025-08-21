//MISTRAL-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

// Cheerful Hexadecimal to Decimal Converter 🌈
int hex_to_decimal(char hex[]) {
    int decimal = 0;
    int i;
    int power = 0;

    for (i = strlen(hex) - 1; i >= 0; i--) {
        if (isdigit(hex[i]))
            decimal += (int) (hex[i] - '0') * pow(16, power++);
        else if (isalpha(hex[i]))
            decimal += (int) (hex[i] - 'A' + 10) * pow(16, power++);
    }

    return decimal;
}

// Decimal to Hexadecimal Converter 🌈
void decimal_to_hex(int decimal, char hex[]) {
    int i = 0;
    int quotient;

    while (decimal > 0) {
        quotient = decimal % 16;
        if (quotient < 10)
            hex[i++] = quotient + '0';
        else
            hex[i++] = quotient + 'A' - 10;
        decimal /= 16;
    }

    hex[i] = '\0';
    reverse_string(hex);
}

// Reverse a string 🌈
void reverse_string(char str[]) {
    int start = 0;
    int end = strlen(str) - 1;
    char temp;

    while (start < end) {
        temp = str[start];
        str[start] = str[end];
        str[end] = temp;
        start++;
        end--;
    }
}

// Print Hexadecimal number in pretty colors 🌈
void print_hex(char hex[]) {
    printf("\033[38;5;202m%s\033[0m", hex);
}

// Main Function 🌈
int main() {
    char hex[10], dec[10];
    int decimal;

    printf("Enter a Hexadecimal number: ");
    scanf("%s", hex);

    decimal = hex_to_decimal(hex);
    printf("Decimal equivalent: %d\n", decimal);

    decimal_to_hex(decimal, hex);
    printf("Hexadecimal equivalent: ");
    print_hex(hex);
    printf("\n");

    return 0;
}