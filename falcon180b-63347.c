//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: Dennis Ritchie
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

int main(void)
{
    char input[100];
    char output[200];
    int i, j;

    // Prompt the user for input
    printf("Enter a hexadecimal number: ");
    fgets(input, sizeof(input), stdin);

    // Convert the input to uppercase
    for (i = 0; input[i]!= '\0'; i++)
    {
        if (isalpha(input[i]))
        {
            input[i] = toupper(input[i]);
        }
    }

    // Check if the input is valid hexadecimal
    if (!isxdigit(input[0]))
    {
        printf("Invalid hexadecimal number\n");
        return 1;
    }

    // Convert the hexadecimal to binary
    j = 0;
    for (i = strlen(input) - 1; i >= 0; i--)
    {
        if (isxdigit(input[i]))
        {
            if (isdigit(input[i]))
            {
                output[j++] = input[i];
            }
            else
            {
                output[j++] = input[i] - 'A' + 10;
            }
        }
    }

    // Output the binary result
    printf("Binary: ");
    for (i = j - 1; i >= 0; i--)
    {
        printf("%c", output[i]);
    }

    printf("\n");

    return 0;
}