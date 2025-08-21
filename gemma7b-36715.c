//Gemma-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

void main()
{
    char input[10], output[20];
    int i, j, n, octal, decimal, binary;

    printf("Shocked Hexadecimal Converter!\n");
    printf("Enter a hexadecimal number: ");

    scanf("%s", input);

    n = strlen(input);

    for (i = 0; i < n; i++)
    {
        if (input[i] >= 'a' && input[i] <= 'f')
        {
            octal = input[i] - 'a' + 10;
        }
        else if (input[i] >= 'A' && input[i] <= 'F')
        {
            octal = input[i] - 'A' + 10;
        }
        else
        {
            printf("Invalid input.\n");
            exit(1);
        }

        decimal = octal * pow(16, j) + decimal;
        j++;
    }

    printf("Equivalent decimal number: %d\n", decimal);

    printf("Equivalent binary number: ");

    binary = decimal;

    while (binary)
    {
        int digit = binary % 2;
        output[j] = digit + '0';
        j--;
        binary /= 2;
    }

    for (i = j; i >= 0; i--)
    {
        printf("%c ", output[i]);
    }

    printf("\n");

    return 0;
}