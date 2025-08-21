//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: funny
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_STRING_LENGTH 1000

int isPalindrome(char *str)
{
    int i, j;
    char cleanStr[MAX_STRING_LENGTH];
    int cleanStrLen = 0;

    // Remove non-alphanumeric characters and convert to lowercase
    for (i = 0; i < strlen(str); i++)
    {
        if (isalnum(str[i]))
        {
            cleanStr[cleanStrLen++] = tolower(str[i]);
        }
    }
    cleanStr[cleanStrLen] = '\0';

    // Check if the cleaned string is equal to its reverse
    for (i = 0, j = cleanStrLen - 1; i < j; i++, j--)
    {
        if (cleanStr[i]!= cleanStr[j])
        {
            return 0;
        }
    }

    return 1;
}

int main()
{
    char inputStr[MAX_STRING_LENGTH];

    printf("Enter a string: ");
    fgets(inputStr, MAX_STRING_LENGTH, stdin);

    // Remove trailing newline character
    inputStr[strcspn(inputStr, "\n")] = '\0';

    if (isPalindrome(inputStr))
    {
        printf("The input string is a palindrome!\n");
    }
    else
    {
        printf("The input string is not a palindrome.\n");
    }

    return 0;
}