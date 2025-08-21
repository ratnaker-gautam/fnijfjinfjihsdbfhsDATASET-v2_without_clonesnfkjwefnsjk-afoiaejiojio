//Gemma-7B DATASET v1.0 Category: Cat Language Translator ; Style: peaceful
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 10

typedef struct CatWord
{
    char *word;
    int frequency;
} CatWord;

CatWord words[MAX_WORDS];

void translate_cat_language(char *sentence)
{
    char *word_start = sentence;
    char *word_end = sentence;

    for (int i = 0; i < MAX_WORDS; i++)
    {
        words[i].word = NULL;
        words[i].frequency = 0;
    }

    while (word_end - word_start)
    {
        char *word = malloc(word_end - word_start + 1);
        strncpy(word, word_start, word_end - word_start);
        word[word_end - word_start] = '\0';

        for (int j = 0; j < MAX_WORDS; j++)
        {
            if (words[j].word == NULL)
            {
                words[j].word = word;
                words[j].frequency = 1;
                break;
            }
            else if (strcmp(word, words[j].word) == 0)
            {
                words[j].frequency++;
            }
        }

        word_start = word_end + 1;
        word_end = sentence + strcspn(word_start, " \t\n") - 1;
    }

    int total_words = 0;
    for (int i = 0; i < MAX_WORDS; i++)
    {
        if (words[i].word)
        {
            total_words++;
        }
    }

    printf("Total words in the sentence: %d\n", total_words);

    for (int i = 0; i < MAX_WORDS; i++)
    {
        if (words[i].word)
        {
            printf("%s: %d\n", words[i].word, words[i].frequency);
        }
    }
}

int main()
{
    translate_cat_language("Meow, my dear human. You are the best!");

    return 0;
}