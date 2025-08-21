//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: innovative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 100

typedef struct Word
{
    char *word;
    int frequency;
} Word;

Word *words;

void load_words(char *text)
{
    char *word_ptr = text;
    words = malloc(MAX_WORDS * sizeof(Word));
    int i = 0;
    while (word_ptr)
    {
        char *word = strdup(word_ptr);
        Word *new_word = &words[i];
        new_word->word = word;
        new_word->frequency = 1;
        i++;
        word_ptr += strlen(word) + 1;
    }
}

int compare_words(Word *a, Word *b)
{
    return strcmp(a->word, b->word);
}

int main()
{
    char *text = "This text contains many spam words, such as free, offer, and buy. It also includes some legitimate words, such as apple, orange, and banana.";
    load_words(text);

    qsort(words, MAX_WORDS, sizeof(Word), compare_words);

    int i = 0;
    for (Word *word = words; word->word; i++)
    {
        printf("%s: %d\n", word->word, word->frequency);
    }

    return 0;
}