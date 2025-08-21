//Falcon2-11B DATASET v1.0 Category: Word Count Tool ; Style: happy
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to count the number of words in a string
int countWords(char *str)
{
    // Initialize variables
    int count = 0;

    // Iterate over the string and count the number of words
    while (*str)
    {
        // Check if the current character is a space or a punctuation
        if (isspace(*str) || ispunct(*str))
        {
            // If so, increment the word count and move to the next character
            count++;
            str++;
        }
        else
        {
            // If not, move to the next character
            str++;
        }
    }

    // Return the word count
    return count;
}

int main()
{
    char str[100];

    // Get the user input
    printf("Enter a string: ");
    fgets(str, sizeof(str), stdin);

    // Remove the trailing newline character
    str[strcspn(str, "\n")] = '\0';

    // Count the number of words in the string
    int wordCount = countWords(str);

    // Print the word count
    printf("Number of words: %d\n", wordCount);

    return 0;
}