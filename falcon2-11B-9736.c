//Falcon2-11B DATASET v1.0 Category: Hexadecimal Converter ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert an integer to hexadecimal
void intToHex(int num, char* hex) {
    int len = 0;
    int remainder = 0;
    int digit = 0;
    int digitCount = 0;

    // Convert the integer to hexadecimal
    while (num > 0) {
        remainder = num % 16;
        num /= 16;

        digit = remainder;

        // Add leading zeros if necessary
        if (digitCount == 0) {
            digitCount = 1;
            len += 1;
        }

        if (digitCount == 2) {
            len += 1;
            digitCount = 0;
        }

        // Add the digit to the hexadecimal string
        hex[len] = (char)(digit + '0');
        len += 1;
    }

    // Add a null terminator to the string
    hex[len] = '\0';
}

int main() {
    int num = 12345;
    char hex[20];

    // Convert the integer to hexadecimal
    intToHex(num, hex);

    // Print the hexadecimal string
    printf("Hexadecimal equivalent of %d is %s\n", num, hex);

    return 0;
}