//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to reverse a string
void reverse(char *str)
{
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++)
    {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

// Function to check if a string is a palindrome
int isPalindrome(char *str)
{
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++)
    {
        if (str[i] != str[len - i - 1])
        {
            return 0;
        }
    }
    return 1;
}

// Function to print all the substrings of a string
void printSubstrings(char *str)
{
    int len = strlen(str);
    for (int i = 0; i < len; i++)
    {
        for (int j = i + 1; j <= len; j++)
        {
            char substring[j - i + 1];
            strncpy(substring, str + i, j - i);
            substring[j - i] = '\0';
            printf("%s\n", substring);
        }
    }
}

// Function to print all the palindromic substrings of a string
void printPalindromicSubstrings(char *str)
{
    int len = strlen(str);
    for (int i = 0; i < len; i++)
    {
        for (int j = i + 1; j <= len; j++)
        {
            char substring[j - i + 1];
            strncpy(substring, str + i, j - i);
            substring[j - i] = '\0';
            if (isPalindrome(substring))
            {
                printf("%s\n", substring);
            }
        }
    }
}

int main()
{
    char str[] = "Hello, world!";

    // Reverse the string
    reverse(str);
    printf("Reversed string: %s\n", str);

    // Check if the string is a palindrome
    if (isPalindrome(str))
    {
        printf("The string is a palindrome.\n");
    }
    else
    {
        printf("The string is not a palindrome.\n");
    }

    // Print all the substrings of the string
    printf("All the substrings of the string:\n");
    printSubstrings(str);

    // Print all the palindromic substrings of the string
    printf("All the palindromic substrings of the string:\n");
    printPalindromicSubstrings(str);

    return 0;
}