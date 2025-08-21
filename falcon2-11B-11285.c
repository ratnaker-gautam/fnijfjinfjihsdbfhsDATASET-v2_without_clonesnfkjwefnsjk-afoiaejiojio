//Falcon2-11B DATASET v1.0 Category: Palindrome Checker ; Style: sophisticated
#include <stdio.h>
#include <string.h>

// Function to check if a given string is a palindrome or not
int isPalindrome(char* str)
{
    // Check if the string is empty or has only one character
    if (*str == '\0' || *str == *str)
        return 1;

    // Get the length of the string
    int len = strlen(str);

    // Reverse the string
    for (int i = 0; i < len / 2; i++)
    {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }

    // Check if the reversed string is equal to the original string
    for (int i = 0; i < len; i++)
    {
        if (str[i]!= str[len - i - 1])
            return 0;
    }

    // If the reversed string is equal to the original string,
    // then it is a palindrome
    return 1;
}

int main()
{
    char str[100];

    // Get the input string
    printf("Enter a string: ");
    fgets(str, sizeof(str), stdin);

    // Remove the newline character from the input string
    str[strcspn(str, "\n")] = '\0';

    // Check if the string is a palindrome or not
    if (isPalindrome(str))
        printf("%s is a palindrome.\n", str);
    else
        printf("%s is not a palindrome.\n", str);

    return 0;
}