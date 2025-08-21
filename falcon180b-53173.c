//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1000

// Function to convert hexadecimal to decimal
int hexToDec(char hex[])
{
    int decimal = 0;
    int i;
    for (i = 0; hex[i]!= '\0'; i++) {
        if (hex[i] >= '0' && hex[i] <= '9') {
            decimal += hex[i] - '0';
        } else if (hex[i] >= 'A' && hex[i] <= 'F') {
            decimal += hex[i] - 'A' + 10;
        } else if (hex[i] >= 'a' && hex[i] <= 'f') {
            decimal += hex[i] - 'a' + 10;
        } else {
            printf("Invalid hexadecimal character: %c\n", hex[i]);
            exit(1);
        }
    }
    return decimal;
}

// Function to convert decimal to hexadecimal
void decToHex(int decimal, char hex[])
{
    int i = 0;
    while (decimal > 0) {
        int rem = decimal % 16;
        if (rem < 10) {
            hex[i++] = rem + '0';
        } else {
            hex[i++] = rem + 'A' - 10;
        }
        decimal /= 16;
    }
    hex[i] = '\0';
    reverse(hex, i);
}

// Function to reverse a string
void reverse(char str[], int length)
{
    char temp;
    int i, j;
    for (i = 0, j = length - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

int main()
{
    char hex[MAX_LENGTH], dec[MAX_LENGTH];
    int hexLength, decimal;
    printf("Enter a hexadecimal number: ");
    scanf("%s", hex);
    hexLength = strlen(hex);
    decimal = hexToDec(hex);
    printf("Decimal equivalent: %d\n", decimal);
    printf("Hexadecimal equivalent: ");
    decToHex(decimal, dec);
    printf("%s\n", dec);
    return 0;
}