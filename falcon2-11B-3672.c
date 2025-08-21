//Falcon2-11B DATASET v1.0 Category: Data mining ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to search a string in another string
int search_string(char* str1, char* str2)
{
    int len1 = strlen(str1);
    int len2 = strlen(str2);
    int i = 0, j = 0;

    while (i < len1 && j < len2)
    {
        if (str1[i] == str2[j])
        {
            i++;
            j++;
        }
        else
        {
            j++;
        }
    }

    if (j == len2)
    {
        return 1;
    }

    return 0;
}

// Function to find all occurrences of a substring in a string
void find_all_occurrences(char* str, char* sub)
{
    int len1 = strlen(str);
    int len2 = strlen(sub);
    int i = 0, j = 0;

    while (i < len1 && j < len2)
    {
        if (str[i] == sub[j])
        {
            i++;
            j++;
        }
        else
        {
            j++;
        }
    }

    printf("All occurrences of '%s' in '%s':\n", sub, str);
    for (int k = i; k < len1; k++)
    {
        printf("%c", str[k]);
    }
    printf("\n");
}

// Main function
int main()
{
    char* str = "Hello, how are you doing today?";
    char* sub = "how";

    find_all_occurrences(str, sub);

    return 0;
}