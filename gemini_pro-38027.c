//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to reverse a string
char *reverse(char *str)
{
    int len = strlen(str);
    char *rev = malloc(len + 1);
    int i, j;
    for (i = 0, j = len - 1; i < len; i++, j--)
    {
        rev[i] = str[j];
    }
    rev[len] = '\0';
    return rev;
}

// Function to check if a string is a palindrome
int is_palindrome(char *str)
{
    char *rev = reverse(str);
    int len = strlen(str);
    for (int i = 0; i < len; i++)
    {
        if (str[i] != rev[i])
        {
            return 0;
        }
    }
    return 1;
}

// Function to check if a string is a pangram
int is_pangram(char *str)
{
    int len = strlen(str);
    int i, j;
    int alpha[26] = {0};
    for (i = 0; i < len; i++)
    {
        if (str[i] >= 'a' && str[i] <= 'z')
        {
            alpha[str[i] - 'a']++;
        }
        else if (str[i] >= 'A' && str[i] <= 'Z')
        {
            alpha[str[i] - 'A']++;
        }
    }
    for (i = 0, j = 0; i < 26; i++)
    {
        if (alpha[i] > 0)
        {
            j++;
        }
    }
    if (j == 26)
    {
        return 1;
    }
    return 0;
}

// Function to print all the permutations of a string
void permute(char *str, int l, int r)
{
    if (l == r)
    {
        printf("%s\n", str);
    }
    else
    {
        for (int i = l; i <= r; i++)
        {
            swap(str[l], str[i]);
            permute(str, l + 1, r);
            swap(str[l], str[i]);
        }
    }
}

// Function to swap two characters
void swap(char *a, char *b)
{
    char temp = *a;
    *a = *b;
    *b = temp;
}

int main()
{
    char str[100];
    int choice;

    printf("Enter a string: ");
    scanf("%[^\n]%*c", str);

    printf("\n1. Reverse the string\n2. Check if the string is a palindrome\n3. Check if the string is a pangram\n4. Print all the permutations of the string\n5. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice)
    {
    case 1:
        printf("The reversed string is: %s\n", reverse(str));
        break;
    case 2:
        if (is_palindrome(str))
        {
            printf("The string is a palindrome\n");
        }
        else
        {
            printf("The string is not a palindrome\n");
        }
        break;
    case 3:
        if (is_pangram(str))
        {
            printf("The string is a pangram\n");
        }
        else
        {
            printf("The string is not a pangram\n");
        }
        break;
    case 4:
        int len = strlen(str);
        permute(str, 0, len - 1);
        break;
    case 5:
        exit(0);
    default:
        printf("Invalid choice\n");
    }

    return 0;
}