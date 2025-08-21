//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_HEX_LENGTH 50

int main(void)
{
    char input[MAX_HEX_LENGTH];
    char hex_output[3*MAX_HEX_LENGTH];
    int i, j;

    printf("Enter a hexadecimal number: ");
    fgets(input, MAX_HEX_LENGTH, stdin);

    // Remove newline character at the end of input
    input[strcspn(input, "\n")] = '\0';

    // Convert input to uppercase
    for (i = 0; input[i]!= '\0'; i++)
    {
        input[i] = toupper(input[i]);
    }

    // Check if input is a valid hexadecimal number
    for (i = 0; input[i]!= '\0'; i++)
    {
        if (!isxdigit(input[i]))
        {
            printf("Error: Invalid input.\n");
            return 1;
        }
    }

    // Convert hexadecimal to decimal
    int decimal = 0;
    for (i = strlen(input) - 1; i >= 0; i--)
    {
        if (input[i] >= '0' && input[i] <= '9')
        {
            decimal += input[i] - '0';
        }
        else
        {
            decimal += input[i] - 'A' + 10;
        }
    }

    // Convert decimal to binary
    char binary_output[MAX_HEX_LENGTH];
    sprintf(binary_output, "%d", decimal);

    // Convert binary to hexadecimal
    for (i = strlen(binary_output) - 1, j = 0; i >= 0; i--, j++)
    {
        if (binary_output[i] == '1')
        {
            sprintf(&hex_output[j*2], "%02X", decimal % 16);
        }
        else
        {
            sprintf(&hex_output[j*2], "%02X", decimal % 16 + 10);
        }
        decimal /= 16;
    }

    // Print the results
    printf("Hexadecimal: %s\n", input);
    printf("Decimal: %s\n", binary_output);
    printf("Binary: %s\n", hex_output);

    return 0;
}