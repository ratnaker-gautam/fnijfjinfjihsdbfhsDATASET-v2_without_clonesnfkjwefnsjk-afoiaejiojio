//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    // Declare a string
    char str[] = "Hello World!";

    // Print the original string
    printf("Original string: %s\n", str);

    // Convert the string to lowercase
    for (int i = 0; str[i] != '\0'; i++)
    {
        str[i] = tolower(str[i]);
    }

    // Print the lowercase string
    printf("Lowercase string: %s\n", str);

    // Convert the string to uppercase
    for (int i = 0; str[i] != '\0'; i++)
    {
        str[i] = toupper(str[i]);
    }

    // Print the uppercase string
    printf("Uppercase string: %s\n", str);

    // Reverse the string
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++)
    {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }

    // Print the reversed string
    printf("Reversed string: %s\n", str);

    // Find the length of the string
    len = strlen(str);
    printf("Length of the string: %d\n", len);

    // Concatenate two strings
    char str2[] = "Goodbye World!";
    strcat(str, str2);

    // Print the concatenated string
    printf("Concatenated string: %s\n", str);

    // Compare two strings
    int result = strcmp(str, str2);
    if (result == 0)
    {
        printf("The strings are equal.\n");
    }
    else if (result < 0)
    {
        printf("The first string is less than the second string.\n");
    }
    else
    {
        printf("The first string is greater than the second string.\n");
    }

    // Find a substring in a string
    char *substr = strstr(str, "World");
    if (substr != NULL)
    {
        printf("The substring was found.\n");
    }
    else
    {
        printf("The substring was not found.\n");
    }

    // Tokenize a string
    char *token = strtok(str, " ");
    while (token != NULL)
    {
        printf("Token: %s\n", token);
        token = strtok(NULL, " ");
    }

    // Remove all whitespaces from a string
    int j = 0;
    for (int i = 0; str[i] != '\0'; i++)
    {
        if (str[i] != ' ')
        {
            str[j++] = str[i];
        }
    }
    str[j] = '\0';

    // Print the string without whitespaces
    printf("String without whitespaces: %s\n", str);

    return 0;
}