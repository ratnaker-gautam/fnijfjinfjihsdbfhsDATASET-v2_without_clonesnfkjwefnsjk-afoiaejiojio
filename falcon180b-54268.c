//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to convert hexadecimal to decimal
int hexToDec(char hex[])
{
    int decimal = 0, i;
    for(i = strlen(hex) - 1; i >= 0; i--)
    {
        if(hex[i] >= '0' && hex[i] <= '9')
        {
            decimal += hex[i] - '0';
        }
        else if(hex[i] >= 'A' && hex[i] <= 'F')
        {
            decimal += hex[i] - 'A' + 10;
        }
        else if(hex[i] >= 'a' && hex[i] <= 'f')
        {
            decimal += hex[i] - 'a' + 10;
        }
        else
        {
            return -1;
        }
    }
    return decimal;
}

// Function to convert decimal to hexadecimal
void decToHex(int decimal, char hex[])
{
    int i = 0;
    char hexDigits[] = "0123456789ABCDEF";
    while(decimal!= 0)
    {
        hex[i++] = hexDigits[decimal % 16];
        decimal /= 16;
    }
    hex[i] = '\0';
    reverse(hex, i);
}

// Function to convert RGB to hexadecimal
void rgbToHex(int r, int g, int b, char hex[])
{
    sprintf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to convert hexadecimal to RGB
void hexToRgb(char hex[], int *r, int *g, int *b)
{
    int decimal;
    sscanf(hex, "#%02X%02X%02X", r, g, b);
}

// Function to reverse a string
void reverse(char str[], int length)
{
    char temp;
    for(int i = 0; i < length / 2; i++)
    {
        temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

int main()
{
    char hex[8];
    int decimal, r, g, b;
    printf("Enter a hexadecimal number: ");
    scanf("%s", hex);
    decimal = hexToDec(hex);
    if(decimal!= -1)
    {
        printf("Decimal equivalent: %d\n", decimal);
        printf("RGB equivalent: ");
        rgbToHex(decimal / (256 * 256), (decimal % (256 * 256)) / 256, decimal % 256, hex);
        hexToRgb(hex, &r, &g, &b);
        printf("R: %d, G: %d, B: %d\n", r, g, b);
    }
    else
    {
        printf("Invalid hexadecimal number\n");
    }
    return 0;
}