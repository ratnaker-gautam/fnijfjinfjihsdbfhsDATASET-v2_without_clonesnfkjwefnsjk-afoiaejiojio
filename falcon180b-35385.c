//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100

typedef struct {
    char *word;
    int count;
} Word;

typedef struct {
    Word *words;
    int num_words;
} WordCount;

void add_word(WordCount *wc, char *word) {
    Word *new_word = malloc(sizeof(Word));
    new_word->word = strdup(word);
    new_word->count = 1;
    wc->words = realloc(wc->words, sizeof(Word) * (wc->num_words + 1));
    wc->words[wc->num_words] = *new_word;
    wc->num_words++;
}

void print_word_counts(WordCount *wc) {
    for (int i = 0; i < wc->num_words; i++) {
        printf("%s: %d\n", wc->words[i].word, wc->words[i].count);
    }
}

int main() {
    WordCount wc = {0};
    char *line = NULL;
    size_t line_size = 0;

    while ((getline(&line, &line_size, stdin))!= -1) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            char *word = strtok(token, "\"'");
            if (word!= NULL) {
                char *clean_word = strdup(word);
                for (int i = 0; i < strlen(clean_word); i++) {
                    if (!isalpha(clean_word[i])) {
                        clean_word[i] = '\0';
                        break;
                    }
                }
                add_word(&wc, clean_word);
                free(clean_word);
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    print_word_counts(&wc);

    return 0;
}