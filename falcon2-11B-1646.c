//Falcon2-11B DATASET v1.0 Category: Hexadecimal Converter ; Style: lively
#include <stdio.h>

// Function to convert a decimal number to its hexadecimal equivalent
int decimalToHexadecimal(int decimal) {
    // Initialize an array to store the hexadecimal digits
    int hexadecimal[16] = {0};
    
    // Convert the decimal number to its binary equivalent
    int binary = 0;
    while (decimal > 0) {
        binary = binary * 2 + decimal % 2;
        decimal /= 2;
    }
    
    // Convert the binary number to its hexadecimal equivalent
    int i = 15;
    while (binary!= 0) {
        hexadecimal[i] = binary % 16;
        binary /= 16;
        i--;
    }
    
    // Convert the hexadecimal digits to their ASCII equivalent
    char hexadecimalString[17] = "";
    for (int j = 15; j >= 0; j--) {
        if (hexadecimal[j] == 0) {
            hexadecimalString[j] = '0';
        } else if (hexadecimal[j] == 1) {
            hexadecimalString[j] = '1';
        } else if (hexadecimal[j] == 2) {
            hexadecimalString[j] = '2';
        } else if (hexadecimal[j] == 3) {
            hexadecimalString[j] = '3';
        } else if (hexadecimal[j] == 4) {
            hexadecimalString[j] = '4';
        } else if (hexadecimal[j] == 5) {
            hexadecimalString[j] = '5';
        } else if (hexadecimal[j] == 6) {
            hexadecimalString[j] = '6';
        } else if (hexadecimal[j] == 7) {
            hexadecimalString[j] = '7';
        } else if (hexadecimal[j] == 8) {
            hexadecimalString[j] = '8';
        } else if (hexadecimal[j] == 9) {
            hexadecimalString[j] = '9';
        } else if (hexadecimal[j] == 10) {
            hexadecimalString[j] = 'A';
        } else if (hexadecimal[j] == 11) {
            hexadecimalString[j] = 'B';
        } else if (hexadecimal[j] == 12) {
            hexadecimalString[j] = 'C';
        } else if (hexadecimal[j] == 13) {
            hexadecimalString[j] = 'D';
        } else if (hexadecimal[j] == 14) {
            hexadecimalString[j] = 'E';
        } else if (hexadecimal[j] == 15) {
            hexadecimalString[j] = 'F';
        }
    }
    
    // Return the hexadecimal string
    return hexadecimalString[15];
}

int main() {
    // Prompt the user for a decimal number
    printf("Enter a decimal number: ");
    int decimal;
    scanf("%d", &decimal);
    
    // Convert the decimal number to its hexadecimal equivalent
    int hexadecimal = decimalToHexadecimal(decimal);
    
    // Print the hexadecimal equivalent
    printf("The hexadecimal equivalent is: %c\n", hexadecimal);
    
    return 0;
}