//Gemma-7B DATASET v1.0 Category: Text Summarizer ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>

#define MAX_BUFFER_SIZE 512

int main()
{
    char text[MAX_BUFFER_SIZE];
    char summary[MAX_BUFFER_SIZE];

    // Get the text to be summarized
    printf("Enter text: ");
    fgets(text, MAX_BUFFER_SIZE, stdin);

    // Summarize the text
    summarize_text(text, summary);

    // Print the summary
    printf("Summary: \n");
    printf("%s", summary);

    return 0;
}

void summarize_text(char *text, char *summary)
{
    int text_length = strlen(text);
    int summary_length = text_length / 4;

    summary = malloc(summary_length);

    // Extract key points from the text
    for (int i = 0; i < text_length; i++)
    {
        if (text[i] == '.' || text[i] == ',')
        {
            char key_point[MAX_BUFFER_SIZE];
            int key_point_length = 0;

            // Extract the key point
            for (int j = i; j < text_length && text[j] != '.' && text[j] != ','; j++)
            {
                key_point[key_point_length++] = text[j];
            }

            // Add the key point to the summary
            strcat(summary, key_point);
            strcat(summary, ". ");
        }
    }

    // Remove excess whitespace from the summary
    summary = remove_excess_whitespace(summary);

    // Return the summary
    return summary;
}

void remove_excess_whitespace(char *summary)
{
    int summary_length = strlen(summary);
    char *new_summary = malloc(summary_length);

    int i = 0;
    int j = 0;

    // Iterate over the summary and remove excess whitespace
    for (i = 0; i < summary_length; i++)
    {
        if (summary[i] != ' ' || summary[i] != '\t')
        {
            new_summary[j++] = summary[i];
        }
    }

    // Return the summary with excess whitespace removed
    return new_summary;
}