//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: medieval
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 100

typedef struct Word {
    char *word;
    int frequency;
} Word;

Word words[MAX_WORDS];

void analyze_text(char *text) {
    char *words_ptr = text;
    char word[MAX_WORDS];
    int i = 0;

    while (words_ptr) {
        word[i] = *words_ptr;
        i++;

        words_ptr++;

        if (word[0] != '\0') {
            insert_word(word);
        }
    }
}

void insert_word(char *word) {
    int i = 0;

    for (i = 0; words[i].word != NULL && strcmp(word, words[i].word) != 0; i++) {}

    if (words[i].word == NULL) {
        words[i].word = malloc(strlen(word) + 1);
        strcpy(words[i].word, word);
        words[i].frequency = 1;
    } else {
        words[i].frequency++;
    }
}

int main() {
    char text[] = "This is a sample text with some spam words. Spam words are often repeated, such as 'spam' and 'free'.";

    analyze_text(text);

    for (int i = 0; words[i].word != NULL; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    return 0;
}