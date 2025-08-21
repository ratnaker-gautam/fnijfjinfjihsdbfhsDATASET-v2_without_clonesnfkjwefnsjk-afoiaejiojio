//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: complete
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 1000

int isPalindrome(char* str);

int main()
{
    char input[MAX_LENGTH];
    printf("Enter a string to check if it is a palindrome: ");
    fgets(input, MAX_LENGTH, stdin);
    if (isPalindrome(input))
    {
        printf("The string is a palindrome.\n");
    }
    else
    {
        printf("The string is not a palindrome.\n");
    }
    return 0;
}

int isPalindrome(char* str)
{
    int length = strlen(str);
    int i = 0, j = length - 1;
    while (i < j)
    {
        if (!isalnum(str[i]))
        {
            i++;
            continue;
        }
        if (!isalnum(str[j]))
        {
            j--;
            continue;
        }
        if (tolower(str[i])!= tolower(str[j]))
        {
            return 0;
        }
        i++;
        j--;
    }
    return 1;
}