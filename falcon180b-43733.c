//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to convert decimal to hexadecimal
void decToHex(int dec, char hex[]) {
    int i = 0, j = 0;
    while (dec!= 0) {
        hex[i++] = (dec % 16) + 48; //48 is ASCII value for 0
        dec /= 16;
    }
    while (i < 8) {
        hex[i++] = '0'; //padding with zeroes
    }
    for (j = 0; j < i - 1; j++) {
        hex[j] = toupper(hex[j]); //converting to uppercase
    }
    hex[i] = '\0';
    reverse(hex); //reversing the string
}

// Function to convert hexadecimal to decimal
int hexToDec(char hex[]) {
    int dec = 0, i = 0, j = strlen(hex) - 1;
    while (i < j) {
        dec += (hex[i] - 48) * pow(16, j - i - 1); //converting from hex to dec
        i++;
    }
    return dec;
}

// Function to reverse a string
void reverse(char s[]) {
    int i, j;
    char c;
    for (i = 0, j = strlen(s) - 1; i < j; i++, j--) {
        c = s[i];
        s[i] = s[j];
        s[j] = c;
    }
}

// Main function
int main() {
    char hex[20] = {0};
    int dec = 0;
    printf("Enter a decimal number: ");
    scanf("%d", &dec);
    decToHex(dec, hex);
    printf("Hexadecimal equivalent: %s\n", hex);
    printf("Decimal equivalent: %d\n", hexToDec(hex));
    return 0;
}