//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

int is_valid_binary(char *binary_str);
void binary_to_decimal(char *binary_str, int *decimal_num);
void decimal_to_binary(int decimal_num, char *binary_str);

int main()
{
    char binary_str[MAX_LENGTH];
    int decimal_num;

    printf("Enter a binary number: ");
    scanf("%s", binary_str);

    if (is_valid_binary(binary_str))
    {
        binary_to_decimal(binary_str, &decimal_num);
        printf("Decimal equivalent: %d\n", decimal_num);
    }
    else
    {
        printf("Invalid binary number.\n");
    }

    return 0;
}

int is_valid_binary(char *binary_str)
{
    int i;

    for (i = 0; i < strlen(binary_str); i++)
    {
        if (!isdigit(binary_str[i]) && binary_str[i]!= '0' && binary_str[i]!= '1')
        {
            return 0;
        }
    }

    return 1;
}

void binary_to_decimal(char *binary_str, int *decimal_num)
{
    int i, j, power = 0;

    for (i = strlen(binary_str) - 1, j = 0; i >= 0; i--, j++)
    {
        if (binary_str[i] == '1')
        {
            *decimal_num += pow(2, power);
        }
        power++;
    }
}

void decimal_to_binary(int decimal_num, char *binary_str)
{
    int remainder, i = 0;

    while (decimal_num > 0)
    {
        remainder = decimal_num % 2;
        binary_str[i] = remainder + '0';
        decimal_num /= 2;
        i++;
    }

    binary_str[i] = '\0';
    reverse(binary_str);
}

void reverse(char *str)
{
    int i, j, temp;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--)
    {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}