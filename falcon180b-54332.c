//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

int main()
{
    char input_string[MAX_SIZE];
    char search_string[MAX_SIZE];
    int search_string_length;
    int input_string_length;
    int search_result;
    int i;
    int j;

    // Get input string from user
    printf("Enter input string: ");
    fgets(input_string, MAX_SIZE, stdin);
    input_string_length = strlen(input_string);

    // Get search string from user
    printf("Enter search string: ");
    fgets(search_string, MAX_SIZE, stdin);
    search_string_length = strlen(search_string);

    // Check if search string is empty
    if (search_string_length == 0)
    {
        printf("Search string cannot be empty.\n");
        return 0;
    }

    // Check if search string is longer than input string
    if (search_string_length > input_string_length)
    {
        printf("Search string cannot be longer than input string.\n");
        return 0;
    }

    // Search for search string in input string
    for (i = 0; i <= input_string_length - search_string_length; i++)
    {
        for (j = 0; j < search_string_length; j++)
        {
            if (input_string[i + j]!= search_string[j])
            {
                break;
            }
        }
        if (j == search_string_length)
        {
            search_result = 1;
            break;
        }
    }

    // Print search result
    if (search_result == 1)
    {
        printf("Search string found in input string.\n");
    }
    else
    {
        printf("Search string not found in input string.\n");
    }

    return 0;
}