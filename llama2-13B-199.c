//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: retro
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

int main(void)
{
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    int i, j, count = 0;

    // Retro-style prompt
    printf("Welcome to the Text Processor v1.0\n");

    // Ask user for input
    printf("Enter a line of text: ");
    fgets(line, MAX_LINE_LENGTH, stdin);

    // Tokenize the line into words
    for (i = 0; line[i] != '\0'; i++)
    {
        if (isalpha(line[i]))
        {
            // Find the start of the current word
            j = i;
            while (isalnum(line[j]) || line[j] == '_')
                j++;

            // Copy the word to the word array
            strncpy(word, line + j - 1, MAX_WORD_LENGTH);
            word[MAX_WORD_LENGTH - 1] = '\0';

            // Increment the word count
            count++;
        }
    }

    // Print the word count
    printf("Number of words: %d\n", count);

    // Print the words in a retro-style list
    for (i = 0; i < count; i++)
    {
        printf("%2d. %s\n", i + 1, word);
    }

    return 0;
}