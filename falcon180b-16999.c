//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert hexadecimal string to decimal integer
int hex_to_dec(char* hex) {
    int dec = 0;
    int len = strlen(hex);
    for (int i = 0; i < len; i++) {
        char c = hex[i];
        if (c >= '0' && c <= '9') {
            dec = dec * 16 + c - '0';
        } else if (c >= 'A' && c <= 'F') {
            dec = dec * 16 + c - 'A' + 10;
        } else if (c >= 'a' && c <= 'f') {
            dec = dec * 16 + c - 'a' + 10;
        } else {
            printf("Invalid hexadecimal character: %c\n", c);
            return -1;
        }
    }
    return dec;
}

// Function to convert decimal integer to hexadecimal string
void dec_to_hex(int dec, char* hex) {
    int i = 0;
    while (dec > 0) {
        int digit = dec % 16;
        if (digit < 10) {
            hex[i++] = digit + '0';
        } else {
            hex[i++] = digit - 10 + 'A';
        }
        dec /= 16;
    }
    hex[i] = '\0';
    reverse(hex, i);
}

// Function to reverse a string
void reverse(char* str, int len) {
    for (int i = 0; i < len / 2; i++) {
        char tmp = str[i];
        str[i] = str[len - 1 - i];
        str[len - 1 - i] = tmp;
    }
}

// Main function
int main() {
    char hex[10], dec[10];
    int choice, num;

    // Loop until the user chooses to quit
    while (1) {
        printf("Enter your choice:\n");
        printf("1. Convert decimal to hexadecimal\n");
        printf("2. Convert hexadecimal to decimal\n");
        printf("3. Quit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                // Convert decimal to hexadecimal
                printf("Enter a decimal number: ");
                scanf("%d", &num);
                dec_to_hex(num, dec);
                printf("Hexadecimal equivalent: %s\n", dec);
                break;

            case 2:
                // Convert hexadecimal to decimal
                printf("Enter a hexadecimal number: ");
                scanf("%s", hex);
                num = hex_to_dec(hex);
                if (num == -1) {
                    printf("Invalid hexadecimal input\n");
                } else {
                    printf("Decimal equivalent: %d\n", num);
                }
                break;

            case 3:
                // Quit
                printf("Exiting program...\n");
                return 0;

            default:
                // Invalid choice
                printf("Invalid choice\n");
        }
    }

    return 0;
}