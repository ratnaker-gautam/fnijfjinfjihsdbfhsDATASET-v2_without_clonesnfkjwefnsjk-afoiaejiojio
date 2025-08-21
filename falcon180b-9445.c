//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: careful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

int isPalindrome(char* str);

int main()
{
    char input[MAX_LENGTH];
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove newline character
    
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
        }
        else if (!isalnum(str[j]))
        {
            j--;
        }
        else if (tolower(str[i])!= tolower(str[j]))
        {
            return 0;
        }
        i++;
        j--;
    }
    
    return 1;
}