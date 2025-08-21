//GEMINI-pro DATASET v1.0 Category: Palindrome Checker ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 1024

int main()
{
    // Get the input string from the user
    char str[MAX_STR_LEN];
    printf("Enter a string to check if it is a palindrome: ");
    fgets(str, MAX_STR_LEN, stdin);

    // Remove all spaces from the string
    int i, j;
    for (i = 0, j = 0; str[i] != '\0'; i++)
    {
        if (str[i] != ' ')
        {
            str[j++] = str[i];
        }
    }
    str[j] = '\0';

    // Convert the string to lowercase
    for (i = 0; str[i] != '\0'; i++)
    {
        str[i] = tolower(str[i]);
    }

    // Check if the string is a palindrome
    int is_palindrome = 1;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--)
    {
        if (str[i] != str[j])
        {
            is_palindrome = 0;
            break;
        }
    }

    // Print the result
    if (is_palindrome)
    {
        printf("The string '%s' is a palindrome.\n", str);
    }
    else
    {
        printf("The string '%s' is not a palindrome.\n", str);
    }

    return 0;
}