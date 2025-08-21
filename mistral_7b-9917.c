//MISTRAL-7B DATASET v1.0 Category: Binary Converter ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BINARY_LENGTH 33

void itob(unsigned int i, char *s, int length)
{
    int j = 0;
    for (; length > 0; length--)
    {
        s[j++] = i % 10 + '0';
        i /= 10;
    }

    s[j] = '\0';
    reverse_string(s);
}

void reverse_string(char *str)
{
    char *start = str;
    char *end = str + strlen(str) - 1;

    while (start < end)
    {
        char temp = *start;
        *start = *end;
        *end = temp;
        start++;
        end--;
    }
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: %s <binary_number>\n", argv[0]);
        exit(1);
    }

    char binary[MAX_BINARY_LENGTH];
    strncpy(binary, argv[1], MAX_BINARY_LENGTH - 1);

    // Remove leading zeros
    int i = 0;
    while (binary[i] == '0' && binary[i] != '\0')
        i++;

    // Calculate decimal value
    unsigned int decimal = 0;
    for (int j = i; j < strlen(binary); j++)
        decimal += pow(2, (strlen(binary) - 1 - j)) * (binary[j] - '0');

    // Convert decimal to string
    char decimal_str[32];
    itob(decimal, decimal_str, 32);

    printf("Decimal equivalent of binary number %s is %s\n", argv[1], decimal_str);

    return 0;
}