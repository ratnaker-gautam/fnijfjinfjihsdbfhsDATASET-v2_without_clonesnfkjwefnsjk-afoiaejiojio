//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_SIZE 100

int main()
{
    char hex[MAX_SIZE];
    char input[MAX_SIZE];
    int i, j, k, n;
    int decimal = 0;
    int binary[8];

    printf("Welcome to the Cheerful Hexadecimal Converter!\n");
    printf("Please enter a hexadecimal number: ");
    fgets(input, MAX_SIZE, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Check if input is valid hexadecimal number
    for (i = 0; i < strlen(input); i++)
    {
        if (!isxdigit(input[i]))
        {
            printf("Invalid hexadecimal number.\n");
            return 0;
        }
    }

    // Convert hexadecimal to decimal
    for (i = 0, j = strlen(input) - 1; i < strlen(input); i++, j--)
    {
        if (input[j] >= 'A' && input[j] <= 'F')
        {
            decimal += (input[j] - 'A' + 10) * pow(16, strlen(input) - i - 1);
        }
        else if (input[j] >= 'a' && input[j] <= 'f')
        {
            decimal += (input[j] - 'a' + 10) * pow(16, strlen(input) - i - 1);
        }
        else
        {
            decimal += (input[j] - '0') * pow(16, strlen(input) - i - 1);
        }
    }

    // Convert decimal to binary
    n = 0;
    while (decimal > 0)
    {
        binary[n++] = decimal % 2;
        decimal /= 2;
    }

    // Reverse binary array
    for (i = 0, j = n - 1; i < j; i++, j--)
    {
        int temp = binary[i];
        binary[i] = binary[j];
        binary[j] = temp;
    }

    // Print binary number
    printf("The binary representation of %s is: ", input);
    for (i = 0; i < n; i++)
    {
        printf("%d", binary[i]);
    }
    printf("\n");

    return 0;
}