//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

// Function to convert decimal to hexadecimal
void dec_to_hex(int decimal, char hexadecimal[])
{
    int i = 0;
    char hex_digit[16] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B', 'C', 'D', 'E', 'F'};

    while (decimal!= 0) {
        hexadecimal[i] = hex_digit[decimal % 16];
        decimal /= 16;
        i++;
    }

    hexadecimal[i] = '\0';
    reverse(hexadecimal);
}

// Function to reverse a string
void reverse(char str[])
{
    int i = 0;
    int j = strlen(str) - 1;
    char temp;

    while (i < j) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

// Function to check if a string is a valid hexadecimal number
int is_hexadecimal(char hexadecimal[])
{
    int i = 0;
    while (hexadecimal[i]!= '\0') {
        if (!isxdigit(hexadecimal[i])) {
            return 0;
        }
        i++;
    }
    return 1;
}

int main()
{
    int decimal;
    char hexadecimal[100];

    printf("Enter a decimal number: ");
    scanf("%d", &decimal);

    dec_to_hex(decimal, hexadecimal);

    if (is_hexadecimal(hexadecimal)) {
        printf("Hexadecimal representation: %s\n", hexadecimal);
    } else {
        printf("Invalid input. Please enter a valid decimal number.\n");
    }

    return 0;
}