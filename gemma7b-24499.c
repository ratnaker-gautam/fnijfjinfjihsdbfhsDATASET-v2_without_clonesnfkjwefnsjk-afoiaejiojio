//Gemma-7B DATASET v1.0 Category: Log analysis ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char str[100] = "This is a string to analyze";
    int i, length = 0, vowels = 0, consonants = 0, digits = 0, special_chars = 0;

    // Calculate the length of the string
    for (i = 0; str[i] != '\0'; i++)
    {
        length++;
    }

    // Count the number of vowels
    for (i = 0; str[i] != '\0'; i++)
    {
        if (str[i] >= 'a' && str[i] <= 'z')
        {
            vowels++;
        }
    }

    // Count the number of consonants
    for (i = 0; str[i] != '\0'; i++)
    {
        if (str[i] >= 'a' && str[i] <= 'z')
        {
            consonants++;
        }
    }

    // Count the number of digits
    for (i = 0; str[i] != '\0'; i++)
    {
        if (str[i] >= '0' && str[i] <= '9')
        {
            digits++;
        }
    }

    // Count the number of special characters
    for (i = 0; str[i] != '\0'; i++)
    {
        if (str[i] < 'a' || str[i] > 'z')
        {
            special_chars++;
        }
    }

    // Print the results
    printf("The length of the string is: %d\n", length);
    printf("The number of vowels is: %d\n", vowels);
    printf("The number of consonants is: %d\n", consonants);
    printf("The number of digits is: %d\n", digits);
    printf("The number of special characters is: %d\n", special_chars);

    return 0;
}