//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_SENTENCE_LENGTH 20
#define WORD_LENGTH_MIN 3
#define WORD_LENGTH_MAX 10

typedef struct {
    char *word;
    int length;
} Word;

void generate_random_word(char *word) {
    int length = rand() % (WORD_LENGTH_MAX - WORD_LENGTH_MIN + 1) + WORD_LENGTH_MIN;
    int i;
    for (i = 0; i < length; i++) {
        word[i] = rand() % 26 + 'a';
    }
    word[length] = '\0';
}

int main() {
    srand(time(NULL));
    int num_words = rand() % MAX_WORDS + 1;
    Word words[MAX_WORDS];
    int i;
    for (i = 0; i < num_words; i++) {
        char word[MAX_SENTENCE_LENGTH];
        generate_random_word(word);
        words[i].word = strdup(word);
        words[i].length = strlen(word);
    }
    int num_sentences = rand() % 10 + 1;
    for (i = 0; i < num_sentences; i++) {
        int sentence_length = rand() % MAX_SENTENCE_LENGTH + 1;
        char sentence[MAX_SENTENCE_LENGTH];
        int j;
        for (j = 0; j < sentence_length; j++) {
            int word_index = rand() % num_words;
            strncat(sentence, words[word_index].word, words[word_index].length);
            if (j < sentence_length - 1) {
                strncat(sentence, " ", 1);
            }
        }
        printf("%s\n", sentence);
    }
    return 0;
}