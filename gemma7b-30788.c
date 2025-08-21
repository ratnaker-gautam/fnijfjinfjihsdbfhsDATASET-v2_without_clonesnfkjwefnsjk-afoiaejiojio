//Gemma-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: lively
#include <stdio.h>
#include <stdlib.h>

void main()
{
    char input[10] = "";
    int i = 0, number = 0, hex_value = 0, remainder = 0;

    printf("Enter a hexadecimal number: ");
    scanf("%s", input);

    // Iterate over the input string to convert each character to its hexadecimal value
    for (i = 0; input[i] != '\0'; i++)
    {
        // Convert the character to upper case
        input[i] = toupper(input[i]);

        // Check if the character is a number or a letter
        if (input[i] >= 'a' && input[i] <= 'f')
        {
            // Subtract 58 from the character to get its numerical value
            number = input[i] - 58;
        }
        else if (input[i] >= 'A' && input[i] <= 'F')
        {
            // Subtract 58 from the character to get its numerical value
            number = input[i] - 58;
        }
        else
        {
            printf("Invalid input.\n");
            return;
        }

        // Calculate the hexadecimal value of the character
        hex_value = (number * 16) + remainder;

        // Store the hexadecimal value in the output
        remainder = hex_value % 16;
        hex_value /= 16;

        // Convert the hexadecimal value to a character
        char hex_character = 'a' + remainder;

        // Print the character
        printf("%c ", hex_character);
    }

    // Print a newline
    printf("\n");

    return 0;
}