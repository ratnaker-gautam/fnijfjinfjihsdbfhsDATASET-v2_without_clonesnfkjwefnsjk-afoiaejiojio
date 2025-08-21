//Falcon2-11B DATASET v1.0 Category: Spell checking ; Style: active
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to check if a word is a palindrome
int isPalindrome(char *str)
{
    int i, j;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--)
    {
        if (tolower(str[i])!= tolower(str[j]))
            return 0;
    }
    return 1;
}

// Function to check if a word is a valid word
int isValidWord(char *str)
{
    int i;
    for (i = 0; i < strlen(str); i++)
    {
        if (!isalpha(str[i]))
            return 0;
    }
    return 1;
}

// Function to check if a word is spelled correctly
int isCorrectlySpelled(char *str)
{
    int i, j;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--)
    {
        if (tolower(str[i])!= tolower(str[j]))
            return 0;
    }
    return 1;
}

// Function to spell check a word
int spellCheck(char *str)
{
    // Check if the word is a palindrome
    if (isPalindrome(str))
    {
        // Check if the word is a valid word
        if (isValidWord(str))
        {
            // Check if the word is spelled correctly
            if (isCorrectlySpelled(str))
            {
                return 1;
            }
        }
    }
    return 0;
}

int main()
{
    char str[100];
    printf("Enter a word: ");
    fgets(str, sizeof(str), stdin);
    if (spellCheck(str))
        printf("%s is spelled correctly\n", str);
    else
        printf("%s is spelled incorrectly\n", str);
    return 0;
}