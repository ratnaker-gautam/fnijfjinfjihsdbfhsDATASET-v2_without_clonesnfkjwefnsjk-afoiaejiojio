//Gemma-7B DATASET v1.0 Category: Text Summarizer ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 2048

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    char summary[MAX_BUFFER_SIZE];
    int buffer_size = 0;
    int summary_size = 0;
    int i = 0;
    int read_flag = 0;
    FILE *fp;

    fp = fopen("text.txt", "r");
    if (fp == NULL)
    {
        printf("Error opening file.\n");
        return 1;
    }

    // Read text from file until the buffer is full or the end of the file is reached
    while (buffer_size < MAX_BUFFER_SIZE && !feof(fp))
    {
        char read_char = fgetc(fp);
        buffer[buffer_size++] = read_char;
    }

    fclose(fp);

    // Summarize the text by removing stop words and punctuation
    for (i = 0; i < buffer_size; i++)
    {
        if (buffer[i] >= 'a' && buffer[i] <= 'z')
        {
            summary[summary_size++] = buffer[i];
        }
    }

    // Print the summary
    printf("Summary: \n");
    for (i = 0; i < summary_size; i++)
    {
        printf("%c ", summary[i]);
    }

    return 0;
}