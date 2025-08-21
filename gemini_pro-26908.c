//GEMINI-pro DATASET v1.0 Category: Palindrome Checker ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STRING_LEN 1024

// Function to check if a string is a palindrome
int is_palindrome(char *str)
{
    // Get the length of the string
    int len = strlen(str);

    // Check if the string is empty or has only one character
    if (len <= 1)
        return 1;

    // Declare two pointers, one at the beginning and one at the end of the string
    char *start = str;
    char *end = str + len - 1;

    // Compare the characters at the start and end of the string
    while (start < end)
    {
        // Ignore case and compare the characters
        if (tolower(*start) != tolower(*end))
            return 0;

        // Move the pointers towards the middle of the string
        start++;
        end--;
    }

    // If all the characters match, the string is a palindrome
    return 1;
}

// Function to remove all non-alphanumeric characters from a string
void remove_non_alphanumeric(char *str)
{
    char *dest = str;
    for (char *src = str; *src != '\0'; src++)
    {
        if (isalnum(*src))
            *dest++ = *src;
    }
    *dest = '\0';
}

// Function to get a string from the user
void get_string(char *str, int max_len)
{
    printf("Enter a string: ");
    fgets(str, max_len, stdin);

    // Remove the newline character from the string
    str[strcspn(str, "\n")] = '\0';
}

// Main function
int main()
{
    // Declare a string to store the user input
    char str[MAX_STRING_LEN];

    // Get a string from the user
    get_string(str, MAX_STRING_LEN);

    // Remove all non-alphanumeric characters from the string
    remove_non_alphanumeric(str);

    // Check if the string is a palindrome
    if (is_palindrome(str))
        printf("%s is a palindrome\n", str);
    else
        printf("%s is not a palindrome\n", str);

    return 0;
}