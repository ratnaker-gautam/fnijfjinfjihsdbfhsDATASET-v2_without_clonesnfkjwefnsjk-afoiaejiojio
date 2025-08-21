//Gemma-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

void main()
{
    char input[10] = "";
    char output[20] = "";
    int i = 0;
    int num = 0;
    int hex_val = 0;

    printf("Enter a hexadecimal number: ");
    scanf("%s", input);

    // Iterate over the input string to convert characters to numbers
    for (i = 0; input[i] != '\0'; i++)
    {
        // Convert character to uppercase
        input[i] = toupper(input[i]);

        // Validate character is a hex digit
        if ((input[i] >= 'A' && input[i] <= 'F') || (input[i] >= '0' && input[i] <= '9'))
        {
            // Calculate number value of the character
            num = input[i] - 'A' + 10;

            // Multiply number value by the appropriate power of 16 and add to the total hex value
            hex_val += num * pow(16, i);
        }
        else
        {
            printf("Error: Invalid input.\n");
            exit(1);
        }
    }

    // Convert the total hex value to a hexadecimal string
    i = 0;
    while (hex_val > 0)
    {
        int digit = hex_val % 16;
        char hex_digit = 'A' + digit;
        output[i] = hex_digit;
        hex_val /= 16;
        i++;
    }

    // Print the converted hexadecimal number
    printf("Converted hexadecimal number: ");
    for (i = 0; output[i] != '\0'; i++)
    {
        printf("%c ", output[i]);
    }
    printf("\n");

    return 0;
}