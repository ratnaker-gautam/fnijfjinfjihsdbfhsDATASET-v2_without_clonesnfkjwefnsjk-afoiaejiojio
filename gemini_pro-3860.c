//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to find the first occurrence of a substring in a string
int strstr_index(const char *str, const char *substr)
{
    int i, j;
    int len_str = strlen(str);
    int len_substr = strlen(substr);

    if (len_substr > len_str)
    {
        return -1;
    }

    for (i = 0; i <= len_str - len_substr; i++)
    {
        for (j = 0; j < len_substr; j++)
        {
            if (str[i + j] != substr[j])
            {
                break;
            }
        }

        if (j == len_substr)
        {
            return i;
        }
    }

    return -1;
}

int main()
{
    char *str = "Hello, world!";
    char *substr = "world";

    int index = strstr_index(str, substr);

    if (index == -1)
    {
        printf("Substring not found.\n");
    }
    else
    {
        printf("Substring found at index %d.\n", index);
    }

    return 0;
}