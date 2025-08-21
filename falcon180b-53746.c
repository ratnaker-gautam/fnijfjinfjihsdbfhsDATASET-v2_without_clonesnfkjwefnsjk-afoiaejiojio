//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

// Function to convert decimal to hexadecimal
void dec_to_hex(int dec, char hex[]) {
    int i = 0;
    while (dec!= 0) {
        int rem = dec % 16;
        if (rem < 10) {
            hex[i] = rem + 48;  // ASCII value of 0-9
        } else {
            hex[i] = rem + 55;  // ASCII value of A-F
        }
        dec /= 16;
        i++;
    }
    hex[i] = '\0';  // Terminate the string with null character
    reverse_string(hex);  // Reverse the hexadecimal string
}

// Function to reverse a string
void reverse_string(char str[]) {
    int i = 0, j = strlen(str) - 1;
    while (i < j) {
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

// Function to convert hexadecimal to decimal
int hex_to_dec(char hex[]) {
    int dec = 0, i = 0;
    while (hex[i]!= '\0') {
        if (isdigit(hex[i])) {
            dec = dec * 16 + (hex[i] - 48);  // ASCII value of 0-9
        } else if (isupper(hex[i])) {
            dec = dec * 16 + (hex[i] - 55);  // ASCII value of A-F
        } else {
            printf("Invalid hexadecimal character: %c\n", hex[i]);
            exit(1);  // Exit the program with an error code
        }
        i++;
    }
    return dec;
}

// Main function
int main() {
    char hex[100], dec[100];
    int choice, dec_val;
    printf("Welcome to the C Hexadecimal Converter!\n");
    printf("Enter 1 to convert decimal to hexadecimal\n");
    printf("Enter 2 to convert hexadecimal to decimal\n");
    scanf("%d", &choice);
    if (choice == 1) {
        printf("Enter a decimal number: ");
        scanf("%s", dec);
        dec_to_hex(atoi(dec), hex);
        printf("Hexadecimal representation: %s\n", hex);
    } else if (choice == 2) {
        printf("Enter a hexadecimal number: ");
        scanf("%s", hex);
        dec_val = hex_to_dec(hex);
        printf("Decimal representation: %d\n", dec_val);
    } else {
        printf("Invalid choice!\n");
        exit(1);  // Exit the program with an error code
    }
    return 0;
}