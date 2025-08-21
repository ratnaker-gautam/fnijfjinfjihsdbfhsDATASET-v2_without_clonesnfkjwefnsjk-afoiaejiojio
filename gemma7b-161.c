//Gemma-7B DATASET v1.0 Category: Text Summarizer ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>

char **summarize_text(char *text)
{
    char **summary = NULL;
    int summary_length = 0;
    int text_length = strlen(text);

    // Allocate memory for the summary
    summary = malloc(text_length / 2);

    // Iterate over the text and extract key points
    for (int i = 0; i < text_length; i++)
    {
        // Check if the character is a punctuation mark
        if (text[i] == '.' || text[i] == '!' || text[i] == '?')
        {
            // If the summary length is greater than 0, add the previous key point to the summary
            if (summary_length > 0)
            {
                summary[summary_length - 1] = '\0';
            }

            // Allocate memory for the next key point
            summary = realloc(summary, (summary_length + 1) * sizeof(char *));

            // Add the key point to the summary
            summary[summary_length++] = text[i - 1];
        }
    }

    // Add the final key point to the summary
    summary[summary_length - 1] = '\0';

    return summary;
}

int main()
{
    char *text = "The quick brown fox jumps over the lazy dog.";
    char **summary = summarize_text(text);

    // Print the summary
    printf("%s", summary);

    // Free the memory allocated for the summary
    free(summary);

    return 0;
}