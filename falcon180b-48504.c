//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: modular
#include <stdio.h>
#include <stdlib.h>

#define MAX_LENGTH 100

void convert_hexadecimal_to_decimal(char* hexadecimal, int length, int* decimal);
void convert_decimal_to_hexadecimal(int decimal, char* hexadecimal);

int main()
{
    char hexadecimal[MAX_LENGTH];
    int decimal;

    printf("Enter a hexadecimal number: ");
    scanf("%s", hexadecimal);

    convert_hexadecimal_to_decimal(hexadecimal, strlen(hexadecimal), &decimal);

    printf("Decimal equivalent: %d\n", decimal);

    convert_decimal_to_hexadecimal(decimal, hexadecimal);

    printf("Hexadecimal equivalent: %s\n", hexadecimal);

    return 0;
}

void convert_hexadecimal_to_decimal(char* hexadecimal, int length, int* decimal)
{
    int i;
    int power = 0;

    for (i = length - 1; i >= 0; i--)
    {
        if (hexadecimal[i] >= '0' && hexadecimal[i] <= '9')
        {
            *decimal += hexadecimal[i] - '0';
        }
        else if (hexadecimal[i] >= 'A' && hexadecimal[i] <= 'F')
        {
            *decimal += hexadecimal[i] - 'A' + 10;
        }
        else
        {
            printf("Error: Invalid hexadecimal number\n");
            exit(1);
        }

        *decimal *= 16;
    }
}

void convert_decimal_to_hexadecimal(int decimal, char* hexadecimal)
{
    int i = 0;
    int remainder;

    while (decimal!= 0)
    {
        remainder = decimal % 16;

        if (remainder < 10)
        {
            hexadecimal[i] = remainder + '0';
        }
        else
        {
            hexadecimal[i] = remainder - 10 + 'A';
        }

        i++;
        decimal /= 16;
    }

    hexadecimal[i] = '\0';
    reverse(hexadecimal, i);
}

void reverse(char* str, int length)
{
    int i;
    char temp;

    for (i = 0; i < length / 2; i++)
    {
        temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}