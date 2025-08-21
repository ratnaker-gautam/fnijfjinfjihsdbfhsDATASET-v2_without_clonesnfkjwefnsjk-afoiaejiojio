//Gemma-7B DATASET v1.0 Category: Log analysis ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char str[1024] = "This is a string with a lot of text, including some numbers and symbols! $%^&*()_+-={}[]|~";
    int i = 0;
    int count = 0;

    // Iterate over the string and count the number of characters
    while (str[i] != '\0')
    {
        i++;
        count++;
    }

    // Print the number of characters
    printf("The number of characters in the string is: %d\n", count);

    // Count the number of words in the string
    char word[20] = "";
    int words = 0;
    i = 0;

    // Iterate over the string and count the number of words
    while (str[i] != '\0')
    {
        if (str[i] == ' ')
        {
            words++;
        }
        strcpy(word, str + i);
        i++;
    }

    // Print the number of words in the string
    printf("The number of words in the string is: %d\n", words);

    // Count the number of vowels in the string
    int vowels = 0;
    i = 0;

    // Iterate over the string and count the number of vowels
    while (str[i] != '\0')
    {
        if (str[i] >= 'a' && str[i] <= 'z')
        {
            vowels++;
        }
        i++;
    }

    // Print the number of vowels in the string
    printf("The number of vowels in the string is: %d\n", vowels);

    return 0;
}