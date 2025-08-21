//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: Linus Torvalds
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 1024

int main()
{
    char text[MAX_WORDS];

    printf("Enter text: ");
    fgets(text, MAX_WORDS, stdin);

    // Split text into words
    char *words[MAX_WORDS];
    int num_words = split_text(text, words);

    // Check for spam words
    for (int i = 0; i < num_words; i++)
    {
        if (is_spam_word(words[i]))
        {
            printf("WARNING: Word '%s' is suspected to be spam.\n", words[i]);
        }
    }

    return 0;
}

int split_text(char *text, char **words)
{
    char *ptr = text;
    int num_words = 0;

    while (ptr)
    {
        // Find the next word
        char *word = strchr(ptr, ' ');
        if (!word)
        {
            word = ptr + strlen(ptr);
        }

        // Allocate memory for the word
        words[num_words] = malloc(strlen(word) + 1);
        strcpy(words[num_words], word);

        // Increment the number of words
        num_words++;

        // Move to the next word
        ptr = word + 1;
    }

    return num_words;
}

int is_spam_word(char *word)
{
    char *spam_words[] = {"free", "lottery", "miracle", "prize", "herbal"};

    for (int i = 0; i < 5; i++)
    {
        if (strcmp(word, spam_words[i]) == 0)
        {
            return 1;
        }
    }

    return 0;
}