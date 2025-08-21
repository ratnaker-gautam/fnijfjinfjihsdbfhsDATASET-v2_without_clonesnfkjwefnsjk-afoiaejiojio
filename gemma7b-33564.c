//Gemma-7B DATASET v1.0 Category: Text Summarizer ; Style: authentic
#include <stdio.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char text[MAX_BUFFER_SIZE];
    char summary[MAX_BUFFER_SIZE];
    int text_length = 0;
    int summary_length = 0;
    FILE *fp;

    fp = fopen("text.txt", "r");
    if (fp == NULL)
    {
        return -1;
    }

    // Read text from file
    text_length = read_text(text, fp);

    // Summarize text
    summarize_text(text, summary, &summary_length);

    // Print summary
    printf("Summary:\n");
    printf("%s", summary);

    fclose(fp);
    return 0;
}

int read_text(char *text, FILE *fp)
{
    int length = 0;

    while (!feof(fp))
    {
        char line[MAX_BUFFER_SIZE];
        getline(fp, line, MAX_BUFFER_SIZE);
        strcat(text, line);
        length++;
    }

    return length;
}

void summarize_text(char *text, char *summary, int *summary_length)
{
    int i = 0;
    int summary_size = 0;

    for (i = 0; text[i] != '\0'; i++)
    {
        if (text[i] != '.' && text[i] != '!')
        {
            summary[summary_size] = text[i];
            summary_size++;
        }
    }

    *summary_length = summary_size;
}