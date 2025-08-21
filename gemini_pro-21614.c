//GEMINI-pro DATASET v1.0 Category: Palindrome Checker ; Style: inquisitive
#include <stdio.h>
#include <stdbool.h>

// Function to check if a string is a palindrome
bool isPalindrome(char* str)
{
    // Check if the string is NULL or empty
    if (str == NULL || *str == '\0')
    {
        return true;
    }

    // Find the length of the string
    int len = 0;
    while (str[len] != '\0')
    {
        len++;
    }

    // Compare the first and last characters of the string
    int i = 0;
    int j = len - 1;
    while (i < j)
    {
        if (str[i] != str[j])
        {
            return false;
        }

        i++;
        j--;
    }

    // If all characters match, the string is a palindrome
    return true;
}

// Function to test the isPalindrome function
int main()
{
    // Test the function with different input strings
    char* str1 = "kayak";
    char* str2 = "racecar";
    char* str3 = "palindrome";
    char* str4 = "madam";
    char* str5 = "hello";

    // Print the results
    printf("%s is a palindrome: %d\n", str1, isPalindrome(str1));
    printf("%s is a palindrome: %d\n", str2, isPalindrome(str2));
    printf("%s is a palindrome: %d\n", str3, isPalindrome(str3));
    printf("%s is a palindrome: %d\n", str4, isPalindrome(str4));
    printf("%s is a palindrome: %d\n", str5, isPalindrome(str5));

    return 0;
}