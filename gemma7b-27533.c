//Gemma-7B DATASET v1.0 Category: Text Summarizer ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    char summary[MAX_BUFFER_SIZE];
    int buffer_size = 0;
    int summary_size = 0;
    int read_size = 0;
    FILE *fp = NULL;

    // Open the text file
    fp = fopen("text.txt", "r");
    if (fp == NULL)
    {
        return EXIT_FAILURE;
    }

    // Read the text file
    read_size = fread(buffer, MAX_BUFFER_SIZE, 1, fp);

    // Close the text file
    fclose(fp);

    // Summarize the text
    summarize_text(buffer, summary, &summary_size, read_size);

    // Print the summary
    printf("%s", summary);

    return EXIT_SUCCESS;
}

void summarize_text(char *buffer, char *summary, int *summary_size, int read_size)
{
    int i = 0;
    int j = 0;
    char *token = NULL;
    char *summary_ptr = summary;

    *summary_size = read_size / 10;

    // Tokenize the text
    token = strtok(buffer, " ");

    // Create a summary
    while (token)
    {
        if (strlen(token) > 2)
        {
            strcpy(summary_ptr, token);
            summary_ptr += strlen(token) + 1;
        }

        token = strtok(NULL, " ");
    }

    // Remove trailing newline character
    if (summary_ptr[-1] == '\n')
    {
        summary_ptr--;
    }
}