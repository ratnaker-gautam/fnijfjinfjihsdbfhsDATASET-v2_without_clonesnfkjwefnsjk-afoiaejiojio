//Gemma-7B DATASET v1.0 Category: Word Frequency Counter ; Style: complete
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 1000

typedef struct Word {
    char *word;
    int frequency;
} Word;

Word *word_frequency_counter(char *text) {
    Word *words = NULL;
    int word_count = 0;
    char *word_ptr = text;
    char word[MAX_WORDS];

    while (word_ptr) {
        word_ptr = strchr(word_ptr, ' ') ? strchr(word_ptr, ' ') : NULL;
        strcpy(word, word_ptr);
        word_ptr += strlen(word) + 1;

        Word *new_word = malloc(sizeof(Word));
        new_word->word = strdup(word);
        new_word->frequency = 1;

        if (words) {
            words->frequency++;
        } else {
            words = new_word;
        }

        word_count++;
    }

    words->frequency = word_count;

    return words;
}

int main() {
    char text[] = "This is a sample text for word frequency counter. The text contains many words, including common words like 'the', 'a', 'and', 'of'.";

    Word *words = word_frequency_counter(text);

    for (Word *word = words; word; word++) {
        printf("%s: %d\n", word->word, word->frequency);
    }

    free(words);

    return 0;
}