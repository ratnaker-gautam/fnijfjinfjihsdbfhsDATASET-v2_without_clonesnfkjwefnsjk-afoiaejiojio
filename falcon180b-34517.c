//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: portable
#include <stdio.h>

#define MAX_BINARY_DIGITS 32
#define MAX_DECIMAL_DIGITS 10

// Function to convert binary to decimal
int binaryToDecimal(char binary[]) {
    int decimal = 0, i = 0, j = 0;
    while (binary[i]!= '\0') {
        if (binary[i] == '1') {
            decimal += pow(2, j);
        }
        i++;
        j++;
    }
    return decimal;
}

// Function to convert decimal to binary
void decimalToBinary(int decimal, char binary[]) {
    int i = 0;
    while (decimal!= 0) {
        binary[i++] = (decimal % 2) + '0';
        decimal /= 2;
    }
    binary[i] = '\0';
    reverse(binary, i);
}

// Function to reverse a string
void reverse(char str[], int length) {
    char temp;
    for (int i = 0; i < length / 2; i++) {
        temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

int main() {
    char binary[MAX_BINARY_DIGITS], decimal[MAX_DECIMAL_DIGITS];
    int decimalNumber, binaryNumber;

    printf("Enter a binary number: ");
    scanf("%s", binary);

    decimalNumber = binaryToDecimal(binary);
    printf("\nDecimal equivalent: ");

    if (decimalNumber < 0) {
        printf("Invalid binary number!\n");
        return 0;
    } else {
        sprintf(decimal, "%d", decimalNumber);
        printf("%s\n", decimal);
    }

    printf("Enter a decimal number: ");
    scanf("%s", decimal);

    binaryNumber = atoi(decimal);
    printf("\nBinary equivalent: ");

    if (binaryNumber < 0 || binaryNumber > 1111111111111111111111111111111) {
        printf("Invalid decimal number!\n");
        return 0;
    } else {
        sprintf(binary, "%b", binaryNumber);
        printf("%s\n", binary);
    }

    return 0;
}