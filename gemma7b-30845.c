//Gemma-7B DATASET v1.0 Category: Text Summarizer ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char text[MAX_BUFFER_SIZE];
    char summary[MAX_BUFFER_SIZE];
    int text_length, summary_length;
    FILE *fp;

    // Open the text file
    fp = fopen("text.txt", "r");

    // Read the text file into the text buffer
    if (fp)
    {
        text_length = fread(text, 1, MAX_BUFFER_SIZE, fp);
    }

    // Close the text file
    fclose(fp);

    // Summarize the text using a simple average sentence length
    summary_length = summarize_text(text, summary, text_length);

    // Print the summary
    printf("Summary: %s", summary);

    return 0;
}

int summarize_text(char *text, char *summary, int text_length)
{
    int sentences_per_paragraph = 2;
    int num_paragraphs = text_length / sentences_per_paragraph;
    int summary_length = num_paragraphs * sentences_per_paragraph;
    char **paragraphs = malloc(num_paragraphs * sizeof(char *));

    // Extract the paragraphs from the text
    extract_paragraphs(text, paragraphs, num_paragraphs);

    // Summarize each paragraph
    summarize_paragraphs(paragraphs, summary, sentences_per_paragraph);

    // Free the memory allocated for the paragraphs
    free(paragraphs);

    return summary_length;
}

void extract_paragraphs(char *text, char **paragraphs, int num_paragraphs)
{
    int i = 0;
    char *paragraph = malloc(MAX_BUFFER_SIZE);

    for (i = 0; i < num_paragraphs; i++)
    {
        paragraphs[i] = paragraph;
        paragraph = strchr(text, '\n') + 1;
        text = strchr(text, '\n') + 1;
    }

    free(paragraph);
}

void summarize_paragraphs(char **paragraphs, char *summary, int sentences_per_paragraph)
{
    int i = 0;
    char *sentence = malloc(MAX_BUFFER_SIZE);

    for (i = 0; i < sentences_per_paragraph; i++)
    {
        sentence = strstr(paragraphs[i], ".") + 1;
        strcat(summary, sentence);
        strcat(summary, "\n");
    }

    free(sentence);
}