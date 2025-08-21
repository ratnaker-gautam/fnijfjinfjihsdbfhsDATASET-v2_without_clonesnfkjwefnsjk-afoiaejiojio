//Gemma-7B DATASET v1.0 Category: Text Summarizer ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

void summarize_text(char *text)
{
    char buffer[MAX_BUFFER_SIZE];
    char *p = buffer;
    int words = 0;
    int sentences = 0;
    int lines = 0;

    // Tokenize the text into words, sentences, and lines
    char *tok = strtok(text, " \n\t");
    while (tok)
    {
        words++;
        tok = strtok(NULL, " \n\t");
    }

    tok = strtok(text, ".");
    while (tok)
    {
        sentences++;
        tok = strtok(NULL, ".");
    }

    tok = strtok(text, "\n");
    while (tok)
    {
        lines++;
        tok = strtok(NULL, "\n");
    }

    // Print the summary
    printf("Text Summary:\n");
    printf("Words: %d\n", words);
    printf("Sentences: %d\n", sentences);
    printf("Lines: %d\n", lines);
}

int main()
{
    char text[] = "This is a sample text. It has many words, sentences, and lines. It is a long text. It is a very long text. It has a lot of information.";

    summarize_text(text);

    return 0;
}