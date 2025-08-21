//Gemma-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int num, i, choice, cont = 1;
    char hex[10], bin[10], oct[10];

    // The remnants of the old world
    printf("Welcome to the ruins of the once mighty city of Hexa.\n");
    printf("Please choose an option:\n");

    // Option 1: Convert decimal to hexadecimal
    printf("1. Convert decimal to hexadecimal\n");

    // Option 2: Convert hexadecimal to decimal
    printf("2. Convert hexadecimal to decimal\n");

    // Option 3: Convert hexadecimal to binary
    printf("3. Convert hexadecimal to binary\n");

    // Option 4: Convert hexadecimal to octal
    printf("4. Convert hexadecimal to octal\n");

    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
            printf("Enter a decimal number: ");
            scanf("%d", &num);
            hex_decimal(num, hex);
            printf("The hexadecimal equivalent is: %s\n", hex);
            break;

        case 2:
            printf("Enter a hexadecimal number: ");
            scanf("%s", hex);
            decimal_hex(hex, num);
            printf("The decimal equivalent is: %d\n", num);
            break;

        case 3:
            printf("Enter a hexadecimal number: ");
            scanf("%s", hex);
            hex_binary(hex, bin);
            printf("The binary equivalent is: %s\n", bin);
            break;

        case 4:
            printf("Enter a hexadecimal number: ");
            scanf("%s", hex);
            hex_octal(hex, oct);
            printf("The octal equivalent is: %s\n", oct);
            break;

        default:
            printf("Invalid choice.\n");
    }

    // The remnants of the old world
    printf("Thank you for visiting Hexa. May the odds be ever in your favor.\n");

    return 0;
}

void hex_decimal(int num, char *hex)
{
    int i = 0;
    hex[i] = '\0';

    while (num)
    {
        int digit = num % 16;
        if (digit < 10)
        {
            hex[i++] = '0' + digit;
        }
        else
        {
            hex[i++] = 'a' + digit - 10;
        }
        num /= 16;
    }

    hex[i] = '\0';
}

void decimal_hex(char *hex, int *num)
{
    int i = 0;
    *num = 0;

    for (i = 0; hex[i] != '\0'; i++)
    {
        int digit = hex[i] - '0';
        *num += digit * pow(16, i);
    }
}

void hex_binary(char *hex, char *bin)
{
    int i = 0;
    bin[i] = '\0';

    for (i = 0; hex[i] != '\0'; i++)
    {
        int digit = hex[i] - '0';
        int binary = digit & 0b1111;
        bin[i] = '0' + binary;
    }

    bin[i] = '\0';
}

void hex_octal(char *hex, char *oct)
{
    int i = 0;
    oct[i] = '\0';

    for (i = 0; hex[i] != '\0'; i++)
    {
        int digit = hex[i] - '0';
        int octal = digit & 0b111;
        oct[i] = '0' + octal;
    }

    oct[i] = '\0';
}