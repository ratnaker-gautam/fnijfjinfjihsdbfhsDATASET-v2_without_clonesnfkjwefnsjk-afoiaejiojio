//Falcon2-11B DATASET v1.0 Category: Hexadecimal Converter ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
int main()
{
    srand(time(0));
    char hex_str[128];
    char decimal_str[128];
    int decimal = 0;
    int hexadecimal = 0;
    int i, j, k;
    int hex_index = 0, decimal_index = 0;
    int hex_val = 0, decimal_val = 0;
    int char_val = 0;
    int hex_len = 0, decimal_len = 0;
    int hex_digit = 0, decimal_digit = 0;
    int hex_power = 0, decimal_power = 0;
    int decimal_factor = 1;
    int hex_factor = 1;
    int temp = 0;
    int base = 16;
    int power = 0;
    int mul = 1;
    int len = 0;
    int size = 0;
    char *hex_str_ptr = hex_str;
    char *decimal_str_ptr = decimal_str;
    for (i = 0; i < 128; i++)
    {
        hex_str[i] = '0';
        decimal_str[i] = '0';
    }
    printf("Enter a hexadecimal number:\n");
    scanf("%s", hex_str);
    len = strlen(hex_str);
    size = len * 4;
    for (i = 0; i < size; i++)
    {
        hex_digit = hex_str[i] - '0';
        decimal_digit = hex_digit * decimal_factor;
        hex_str_ptr += hex_power;
        decimal_str_ptr += decimal_power;
        hex_power += 1;
        decimal_power += 1;
        mul *= base;
        decimal_val += decimal_digit;
        hex_val += hex_digit;
        hex_str_ptr = &hex_str[hex_index];
        decimal_str_ptr = &decimal_str[decimal_index];
        hex_index += hex_len;
        decimal_index += decimal_len;
        if (decimal_index >= 128)
        {
            decimal_index = 0;
            decimal_len = 0;
        }
        if (hex_index >= 128)
        {
            hex_index = 0;
            hex_len = 0;
        }
        hex_power = 0;
        decimal_power = 0;
        decimal_factor = 1;
        hex_factor = 1;
        if (decimal_val > 9)
        {
            char_val = decimal_val / 10;
            decimal_val = decimal_val % 10;
            decimal_str[decimal_index] = char_val + '0';
            decimal_index += 1;
            decimal_len += 1;
        }
        if (decimal_val > 0)
        {
            decimal_str[decimal_index] = decimal_val + '0';
            decimal_index += 1;
            decimal_len += 1;
        }
        if (hex_val > 9)
        {
            char_val = hex_val / 10;
            hex_val = hex_val % 10;
            hex_str_ptr[hex_index] = char_val + 'A';
            hex_index += 1;
            hex_len += 1;
        }
        if (hex_val > 0)
        {
            hex_str_ptr[hex_index] = hex_val + '0';
            hex_index += 1;
            hex_len += 1;
        }
    }
    printf("Hexadecimal to decimal conversion:\n");
    printf("%s\n", decimal_str);
    printf("Decimal to hexadecimal conversion:\n");
    printf("%s\n", hex_str);
    return 0;
}