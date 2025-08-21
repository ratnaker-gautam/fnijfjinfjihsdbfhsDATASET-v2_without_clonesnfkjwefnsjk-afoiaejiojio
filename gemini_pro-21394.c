//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to reverse a string
void reverseString(char* str)
{
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++)
    {
        char tmp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = tmp;
    }
}

// Function to check if a string is a palindrome
int isPalindrome(char* str)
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

// Function to find the longest palindrome in a string
char* longestPalindrome(char* str)
{
    int len = strlen(str);
    int maxLen = 1;
    char* longestPal = str;

    for (int i = 0; i < len; i++)
    {
        for (int j = i + 1; j < len; j++)
        {
            int currLen = j - i + 1;
            if (currLen > maxLen && isPalindrome(str + i))
            {
                maxLen = currLen;
                longestPal = str + i;
            }
        }
    }

    return longestPal;
}

int main()
{
    char str1[] = "Hello, world!";
    char str2[] = "racecar";
    char str3[] = "12321";

    // Reverse the first string
    reverseString(str1);
    printf("Reversed string: %s\n", str1);

    // Check if the second string is a palindrome
    int isPal = isPalindrome(str2);
    if (isPal)
    {
        printf("The string is a palindrome.\n");
    }
    else
    {
        printf("The string is not a palindrome.\n");
    }

    // Find the longest palindrome in the third string
    char* longestPal = longestPalindrome(str3);
    printf("Longest palindrome: %s\n", longestPal);

    return 0;
}