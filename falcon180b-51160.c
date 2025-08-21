//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: secure
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

// Function to convert hexadecimal string to int
int hexToInt(char hex[]) {
    int decimal = 0;
    int i = 0;
    while (hex[i]) {
        if (isdigit(hex[i])) {
            decimal = decimal * 16 + hex[i] - '0';
        } else {
            decimal = decimal * 16 + hex[i] - 'A' + 10;
        }
        i++;
    }
    return decimal;
}

// Function to convert decimal to hexadecimal
void decToHex(int decimal, char hex[]) {
    int i = 0;
    while (decimal > 0) {
        hex[i++] = (decimal % 16) + '0';
        if (decimal % 16 == 0 && decimal!= 0) {
            hex[i++] = 'A' - 10;
        }
        decimal /= 16;
    }
    hex[i] = '\0';
    reverse(hex, i);
}

// Function to reverse a string
void reverse(char str[], int start, int end) {
    while (start < end) {
        char temp = str[start];
        str[start] = str[end];
        str[end] = temp;
        start++;
        end--;
    }
}

int main() {
    char hex[100];
    int decimal;

    // Get user input
    printf("Enter a hexadecimal number: ");
    scanf("%s", hex);

    // Convert hexadecimal to decimal
    decimal = hexToInt(hex);

    // Convert decimal to hexadecimal
    decToHex(decimal, hex);

    // Print result
    printf("The hexadecimal number is: %s\n", hex);

    return 0;
}