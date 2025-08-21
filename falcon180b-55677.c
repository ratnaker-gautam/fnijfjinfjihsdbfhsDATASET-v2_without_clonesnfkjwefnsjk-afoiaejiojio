//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 100

// Function to check if a string is a valid binary number
int is_binary(char *str)
{
    int i, len = strlen(str);
    for (i = 0; i < len; i++)
    {
        if (!isdigit(str[i]) && str[i]!= '0' && str[i]!= '1')
        {
            return 0;
        }
    }
    return 1;
}

// Function to check if a string is a valid decimal number
int is_decimal(char *str)
{
    int i, len = strlen(str);
    for (i = 0; i < len; i++)
    {
        if (!isdigit(str[i]))
        {
            return 0;
        }
    }
    return 1;
}

// Function to convert binary to decimal
int binary_to_decimal(char *binary)
{
    int decimal = 0, i, len = strlen(binary);
    for (i = 0; i < len; i++)
    {
        if (binary[i] == '1')
        {
            decimal += pow(2, len - i - 1);
        }
    }
    return decimal;
}

// Function to convert decimal to binary
char *decimal_to_binary(int decimal)
{
    int i, len = 0, rem;
    char *binary = (char *)malloc(MAX_INPUT_SIZE * sizeof(char));
    binary[len++] = '0';
    binary[len++] = 'b';
    while (decimal > 0)
    {
        rem = decimal % 2;
        binary[len++] = rem + '0';
        decimal /= 2;
    }
    binary[len] = '\0';
    reverse(binary, len);
    return binary;
}

// Function to reverse a string
void reverse(char *str, int len)
{
    int i, j;
    char temp;
    for (i = 0, j = len - 1; i < j; i++, j--)
    {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

int main()
{
    char input[MAX_INPUT_SIZE], binary[MAX_INPUT_SIZE], decimal[MAX_INPUT_SIZE];
    int choice, decimal_num, binary_num;
    printf("Enter 1 to convert binary to decimal\n");
    printf("Enter 2 to convert decimal to binary\n");
    scanf("%d", &choice);
    if (choice == 1)
    {
        printf("Enter a binary number: ");
        scanf("%s", input);
        if (is_binary(input))
        {
            binary_num = binary_to_decimal(input);
            sprintf(decimal, "%d", binary_num);
            printf("The decimal equivalent of %s is %s\n", input, decimal);
        }
        else
        {
            printf("Invalid binary number\n");
        }
    }
    else if (choice == 2)
    {
        printf("Enter a decimal number: ");
        scanf("%s", input);
        if (is_decimal(input))
        {
            decimal_num = atoi(input);
            binary_num = decimal_to_binary(decimal_num);
            printf("The binary equivalent of %d is %s\n", decimal_num, binary);
        }
        else
        {
            printf("Invalid decimal number\n");
        }
    }
    else
    {
        printf("Invalid choice\n");
    }
    return 0;
}