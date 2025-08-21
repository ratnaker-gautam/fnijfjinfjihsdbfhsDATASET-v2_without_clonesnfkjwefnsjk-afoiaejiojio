//Gemma-7B DATASET v1.0 Category: Text Summarizer ; Style: sophisticated
#include <stdio.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE] = "";
    char text[] = "This is a sample text to be summarized. It is a long text, so it will be divided into smaller chunks to be processed.";

    // Divide the text into smaller chunks
    char *chunk = strtok(text, " ");
    while (chunk)
    {
        // Process each chunk
        char summary[MAX_BUFFER_SIZE] = "";
        char *word = strtok(chunk, " ");
        while (word)
        {
            // Check if the word is a noun
            if (isNoun(word))
            {
                // Add the word to the summary
                strcat(summary, word);
                strcat(summary, " ");
            }
            word = strtok(NULL, " ");
        }

        // Print the summary
        printf("%s\n", summary);
        chunk = strtok(NULL, " ");
    }

    return 0;
}

int isNoun(char *word)
{
    // List of common nouns
    char *nouns[] = {"person", "place", "thing", "idea"};

    for (int i = 0; i < 4; i++)
    {
        if (strcmp(word, nouns[i]) == 0)
        {
            return 1;
        }
    }

    return 0;
}