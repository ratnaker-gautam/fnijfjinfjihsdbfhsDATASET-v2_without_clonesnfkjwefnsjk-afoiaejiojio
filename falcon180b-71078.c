//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: curious
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_LENGTH 1000

// Function to check if a string is a palindrome
int isPalindrome(char* str)
{
    // Remove all spaces and punctuation marks from the string
    char cleanStr[MAX_LENGTH];
    int j = 0;
    for (int i = 0; i < strlen(str); i++)
    {
        if (isalnum(str[i]))
        {
            cleanStr[j] = tolower(str[i]);
            j++;
        }
    }
    cleanStr[j] = '\0';

    // Check if the cleaned string is equal to its reverse
    int len = strlen(cleanStr);
    for (int i = 0; i < len / 2; i++)
    {
        if (cleanStr[i]!= cleanStr[len - i - 1])
        {
            return 0;
        }
    }

    return 1;
}

int main()
{
    char input[MAX_LENGTH];

    // Prompt the user to enter a string
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);

    // Check if the input string is a palindrome
    if (isPalindrome(input))
    {
        printf("%s is a palindrome.\n", input);
    }
    else
    {
        printf("%s is not a palindrome.\n", input);
    }

    return 0;
}