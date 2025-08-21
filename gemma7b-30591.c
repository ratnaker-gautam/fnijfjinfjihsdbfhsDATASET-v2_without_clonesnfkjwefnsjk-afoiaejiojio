//Gemma-7B DATASET v1.0 Category: Palindrome Checker ; Style: paranoid
#include <stdio.h>
#include <string.h>

int main()
{
    char str[1024];
    int i = 0;
    int flag = 0;

    printf("Enter a string: ");
    fgets(str, 1024, stdin);

    // Paranoia begins
    for (i = 0; str[i] != '\0'; i++)
    {
        // Check if character is not alphabetical
        if ((str[i] < 'a') || (str[i] > 'z'))
        {
            flag = 1;
            break;
        }

        // Check if character is not repeated
        for (int j = 0; j < i; j++)
        {
            if (str[i] == str[j])
            {
                flag = 1;
                break;
            }
        }

        // Check if character is not in alphabetical order
        if (i > 0)
        {
            if (str[i] < str[i - 1])
            {
                flag = 1;
                break;
            }
        }
    }

    // If no paranoia found, print "Palindrome"
    if (flag == 0)
    {
        printf("Your string is a palindrome.\n");
    }
    else
    {
        printf("Your string is not a palindrome.\n");
    }

    return 0;
}