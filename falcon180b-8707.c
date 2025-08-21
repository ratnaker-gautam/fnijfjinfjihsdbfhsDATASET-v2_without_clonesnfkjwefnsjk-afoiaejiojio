//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert decimal to hexadecimal
void decimalToHexadecimal(int decimal) {
    char hexadecimal[9];
    int index = 0;
    while (decimal!= 0) {
        int remainder = decimal % 16;
        if (remainder < 10) {
            hexadecimal[index++] = remainder + '0';
        } else {
            hexadecimal[index++] = remainder + 'A' - 10;
        }
        decimal /= 16;
    }
    hexadecimal[index] = '\0';
    printf("Hexadecimal equivalent: %s\n", hexadecimal);
}

// Function to convert hexadecimal to decimal
int hexadecimalToDecimal(char hexadecimal[]) {
    int decimal = 0;
    int index = strlen(hexadecimal) - 1;
    while (index >= 0) {
        if (hexadecimal[index] >= '0' && hexadecimal[index] <= '9') {
            decimal += hexadecimal[index] - '0';
        } else if (hexadecimal[index] >= 'A' && hexadecimal[index] <= 'F') {
            decimal += hexadecimal[index] - 'A' + 10;
        } else {
            printf("Invalid hexadecimal number\n");
            return -1;
        }
        index--;
    }
    return decimal;
}

// Main function
int main() {
    int choice;
    while (1) {
        printf("Enter your choice:\n1. Decimal to Hexadecimal\n2. Hexadecimal to Decimal\n3. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                int decimal;
                printf("Enter a decimal number: ");
                scanf("%d", &decimal);
                decimalToHexadecimal(decimal);
                break;
            case 2:
                char hexadecimal[9];
                printf("Enter a hexadecimal number: ");
                scanf("%s", hexadecimal);
                int decimalResult = hexadecimalToDecimal(hexadecimal);
                if (decimalResult!= -1) {
                    printf("Decimal equivalent: %d\n", decimalResult);
                }
                break;
            case 3:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
    return 0;
}