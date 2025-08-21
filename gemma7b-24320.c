//Gemma-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char str[1024];
    printf("Enter a hex number: ");
    fgets(str, 1024, stdin);

    // Remove trailing newline character
    str[strcspn(str, "\n")] = '\0';

    // Validate input
    if (!hex_valid(str))
    {
        printf("Invalid input.\n");
        return 1;
    }

    // Convert hex to decimal
    int decimal = hex_to_decimal(str);

    // Print decimal
    printf("Decimal equivalent: %d\n", decimal);

    return 0;
}

int hex_valid(char *str)
{
    // Check for valid characters
    for (int i = 0; str[i] != '\0'; i++)
    {
        if (!((str[i] >= 'a' && str[i] <= 'f') || (str[i] >= 'A' && str[i] <= 'F') || (str[i] >= '0' && str[i] <= '9')))
        {
            return 0;
        }
    }

    // Check for valid length
    if (strlen(str) < 1)
    {
        return 0;
    }

    // Return 1 if valid
    return 1;
}

int hex_to_decimal(char *str)
{
    int decimal = 0;
    int i = 0;

    // Iterate over the string in reverse order
    for (; str[i] != '\0'; i++)
    {
        int digit = str[i] - 'a' + 10;
        decimal += digit * pow(16, strlen(str) - i - 1);
    }

    return decimal;
}