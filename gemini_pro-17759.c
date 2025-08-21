//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to count the number of words in a string
int word_count(char *str)
{
    int count = 0;
    int i = 0;
    while (str[i] != '\0')
    {
        if (str[i] == ' ' || str[i] == '\n' || str[i] == '\t')
        {
            count++;
        }
        i++;
    }
    return count;
}

// Function to count the number of characters in a string
int char_count(char *str)
{
    int count = 0;
    while (str[count] != '\0')
    {
        count++;
    }
    return count;
}

// Function to count the number of lines in a string
int line_count(char *str)
{
    int count = 0;
    int i = 0;
    while (str[i] != '\0')
    {
        if (str[i] == '\n')
        {
            count++;
        }
        i++;
    }
    return count;
}

// Main function
int main()
{
    char *str = "This is a sample string.";

    // Print the number of words in the string
    printf("Number of words: %d\n", word_count(str));

    // Print the number of characters in the string
    printf("Number of characters: %d\n", char_count(str));

    // Print the number of lines in the string
    printf("Number of lines: %d\n", line_count(str));

    return 0;
}