//GEMINI-pro DATASET v1.0 Category: Palindrome Checker ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// Utility function to check if the given character is a palindrome
bool is_palindrome(char ch)
{
    return ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u' ||
           ch == 'A' || ch == 'E' || ch == 'I' || ch == 'O' || ch == 'U';
}

// Utility function to check if the given string is a palindrome
bool is_palindrome_str(char *str)
{
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++)
    {
        if (str[i] != str[len - i - 1])
        {
            return false;
        }
    }
    return true;
}

// Utility function to check if the given number is a palindrome
bool is_palindrome_num(int num)
{
    int reversed = 0, original = num;
    while (num != 0)
    {
        int digit = num % 10;
        reversed = reversed * 10 + digit;
        num /= 10;
    }
    return original == reversed;
}

// Main function to test the palindrome checker functions
int main()
{
    // Test for a character
    char ch = 'a';
    printf("Is '%c' a palindrome? %s\n", ch, is_palindrome(ch) ? "Yes" : "No");

    // Test for a string
    char str[] = "racecar";
    printf("Is \"%s\" a palindrome? %s\n", str, is_palindrome_str(str) ? "Yes" : "No");

    // Test for a number
    int num = 121;
    printf("Is %d a palindrome? %s\n", num, is_palindrome_num(num) ? "Yes" : "No");

    return 0;
}