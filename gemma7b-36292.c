//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: Donald Knuth
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_SENTENCE_LENGTH 255

typedef struct Word {
    char *word;
    int frequency;
} Word;

Word words[MAX_WORDS];

void analyze_sentence(char *sentence) {
    char *words_ptr = sentence;
    char word[MAX_SENTENCE_LENGTH];
    int i = 0;

    while (words_ptr && *words_ptr) {
        word[0] = '\0';
        i = 0;

        while (*words_ptr && !isspace(*words_ptr) && i < MAX_SENTENCE_LENGTH) {
            word[i] = *words_ptr;
            i++;
            words_ptr++;
        }

        Word new_word;
        new_word.word = malloc(strlen(word) + 1);
        strcpy(new_word.word, word);
        new_word.frequency = 1;

        insert_word(new_word);
    }
}

void insert_word(Word word) {
    int i = 0;

    for (i = 0; i < MAX_WORDS && words[i].word; i++) {
        if (strcmp(word.word, words[i].word) == 0) {
            words[i].frequency++;
            return;
        }
    }

    words[i] = word;
}

int main() {
    char sentence[] = "The quick brown fox jumps over the lazy dog.";

    analyze_sentence(sentence);

    for (int i = 0; i < MAX_WORDS && words[i].word; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    return 0;
}