//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1000

// Function to convert hexadecimal to decimal
int hexToDec(char hex[MAX_LENGTH]) {
    int dec = 0;
    int i;
    for (i = 0; i < strlen(hex); i++) {
        if (hex[i] >= '0' && hex[i] <= '9') {
            dec = dec * 16 + (hex[i] - '0');
        } else if (hex[i] >= 'A' && hex[i] <= 'F') {
            dec = dec * 16 + (hex[i] - 'A' + 10);
        } else {
            printf("Invalid character in hexadecimal number.\n");
            exit(1);
        }
    }
    return dec;
}

// Function to convert decimal to hexadecimal
void decToHex(int dec, char hex[MAX_LENGTH]) {
    char hexDigits[] = "0123456789ABCDEF";
    int i = 0;
    while (dec > 0) {
        hex[i++] = hexDigits[dec % 16];
        dec /= 16;
    }
    hex[i] = '\0';
    reverse(hex);
}

// Function to reverse a string
void reverse(char str[MAX_LENGTH]) {
    int i, j;
    char temp;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to convert RGB to hexadecimal
void rgbToHex(int red, int green, int blue, char hex[MAX_LENGTH]) {
    sprintf(hex, "#%02X%02X%02X", red, green, blue);
}

int main() {
    char hex[MAX_LENGTH], rgb[MAX_LENGTH];
    int red, green, blue, dec;

    // Prompt user for hexadecimal number
    printf("Enter a hexadecimal number: ");
    scanf("%s", hex);

    // Convert hexadecimal to decimal
    dec = hexToDec(hex);

    // Convert decimal to RGB
    red = dec / (256 * 256);
    green = (dec / 256) % 256;
    blue = dec % 256;

    // Convert RGB to hexadecimal
    rgbToHex(red, green, blue, rgb);

    // Print results
    printf("The hexadecimal number %s is equivalent to the RGB values %s.\n", hex, rgb);

    return 0;
}