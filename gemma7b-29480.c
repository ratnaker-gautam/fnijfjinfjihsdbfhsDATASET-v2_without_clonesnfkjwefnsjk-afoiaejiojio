//Gemma-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 256

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    int i = 0;
    char input = '\0';
    char hex_output[MAX_BUFFER_SIZE] = "";

    printf("Enter hexadecimal number (hex): ");

    // Get user input
    while (input != '\n')
    {
        input = getc(stdin);
        buffer[i++] = input;
    }

    // Convert input to uppercase
    for (i = 0; buffer[i] != '\0'; i++)
    {
        if (buffer[i] >= 'a')
        {
            buffer[i] -= 32;
        }
    }

    // Convert to hex
    i = 0;
    while (buffer[i] != '\0')
    {
        int num = buffer[i] - '0';
        char hex_digit = 'a' + num;
        hex_output[i++] = hex_digit;
    }

    // Print the converted number
    printf("Converted hexadecimal number (hex): ");
    for (i = 0; hex_output[i] != '\0'; i++)
    {
        printf("%c ", hex_output[i]);
    }

    printf("\n");

    return 0;
}