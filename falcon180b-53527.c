//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: scalable
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_LENGTH 1000

int isPalindrome(char *str, int len)
{
    int i = 0, j = len - 1;
    while (i < j)
    {
        if (tolower(str[i])!= tolower(str[j]))
        {
            return 0;
        }
        i++;
        j--;
    }
    return 1;
}

int main()
{
    char input[MAX_LENGTH];
    int len, i;

    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);
    len = strlen(input);

    for (i = 0; i < len; i++)
    {
        if (!isalnum(input[i]))
        {
            input[i] = '\0';
            len = i;
            break;
        }
    }

    if (isPalindrome(input, len))
    {
        printf("The string is a palindrome.\n");
    }
    else
    {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}