//Gemma-7B DATASET v1.0 Category: Text Summarizer ; Style: safe
#include <stdio.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char text[MAX_BUFFER_SIZE];
    char summary[MAX_BUFFER_SIZE];
    int text_length = 0;
    int summary_length = 0;

    // Get the text to summarize
    printf("Enter text: ");
    fgets(text, MAX_BUFFER_SIZE, stdin);

    // Calculate the text length
    text_length = strlen(text);

    // Summarize the text
    summarize_text(text, summary, text_length, summary_length);

    // Print the summary
    printf("Summary: \n");
    printf("%s", summary);

    return 0;
}

void summarize_text(char *text, char *summary, int text_length, int *summary_length)
{
    int i = 0;
    int summary_start = 0;
    char *words[MAX_BUFFER_SIZE];
    char *word = NULL;

    // Split the text into words
    words[i] = strtok(text, " ");
    while (words[i] != NULL)
    {
        i++;
        words[i] = strtok(NULL, " ");
    }

    // Calculate the summary length
    *summary_length = text_length / 3;

    // Create the summary
    summary[0] = '\0';
    for (i = 0; i < *summary_length; i++)
    {
        word = words[summary_start];
        strcat(summary, word);
        summary_start++;
        strcat(summary, " ");
    }

    // Add a trailing newline to the summary
    summary[*summary_length] = '\n';
}