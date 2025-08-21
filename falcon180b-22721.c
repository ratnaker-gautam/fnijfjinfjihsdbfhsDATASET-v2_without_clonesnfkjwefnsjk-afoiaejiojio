//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

int main()
{
    char input[1000];
    int i = 0;
    int j = 0;
    int length;
    int hex_value;
    char hex_string[1000];

    // Prompt user for input
    printf("Enter a string to convert to hexadecimal: ");
    fgets(input, 1000, stdin);

    // Remove newline character at the end of the input string
    input[strcspn(input, "\n")] = '\0';

    // Get length of input string
    length = strlen(input);

    // Convert string to hexadecimal
    for (i = 0; i < length; i++)
    {
        if (isalpha(input[i]))
        {
            hex_value = tolower(input[i]) - 'a' + 10;
        }
        else if (isdigit(input[i]))
        {
            hex_value = input[i] - '0';
        }
        else
        {
            printf("Invalid character found in input string.\n");
            return 0;
        }

        sprintf(&hex_string[j], "%02X", hex_value);
        j += 2;
    }

    // Print hexadecimal string
    printf("Hexadecimal string: %s\n", hex_string);

    return 0;
}