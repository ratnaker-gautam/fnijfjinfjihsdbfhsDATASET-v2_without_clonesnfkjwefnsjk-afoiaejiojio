//Gemma-7B DATASET v1.0 Category: Text Summarizer ; Style: scientific
#include <stdio.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char text[MAX_BUFFER_SIZE] = "This is a long text that needs to be summarized.";
    char summary[MAX_BUFFER_SIZE] = "";
    int i = 0, j = 0, k = 0, word_count = 0, sentence_count = 0;

    // Calculate the number of words and sentences in the text
    word_count = calculate_word_count(text);
    sentence_count = calculate_sentence_count(text);

    // Summarize the text
    summarize_text(text, summary, word_count, sentence_count);

    // Print the summary
    printf("%s", summary);

    return 0;
}

int calculate_word_count(char *text)
{
    int i = 0, word_count = 0;

    for (i = 0; text[i] != '\0'; i++)
    {
        if (text[i] == ' ' || text[i] == ',' || text[i] == '.' || text[i] == ';')
        {
            word_count++;
        }
    }

    return word_count;
}

int calculate_sentence_count(char *text)
{
    int i = 0, sentence_count = 0;

    for (i = 0; text[i] != '\0'; i++)
    {
        if (text[i] == '.' || text[i] == '!' || text[i] == '?')
        {
            sentence_count++;
        }
    }

    return sentence_count;
}

void summarize_text(char *text, char *summary, int word_count, int sentence_count)
{
    int i = 0, j = 0, k = 0;

    summary[0] = '\0';

    // Calculate the number of sentences to summarize
    int num_sentences_to_summarize = sentence_count / 3;

    // Summarize each sentence
    for (i = 0; i < num_sentences_to_summarize; i++)
    {
        for (j = 0; text[j] != '.' && text[j] != '\0'; j++)
        {
            summary[k] = text[j];
            k++;
        }
        summary[k] = '\0';
    }
}