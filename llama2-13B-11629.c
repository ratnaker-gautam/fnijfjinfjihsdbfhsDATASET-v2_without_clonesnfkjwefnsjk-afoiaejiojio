//LLAMA2-13B DATASET v1.0 Category: Game ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STRING_LENGTH 1024
#define MAX_WORDS 10

typedef struct {
    char *word;
    int count;
} word_t;

static word_t words[MAX_WORDS];
static int word_count = 0;

void init_words(void) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].word = NULL;
        words[i].count = 0;
    }
}

void add_word(const char *word) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }
    words[word_count].word = word;
    words[word_count].count = 1;
    word_count++;
}

void print_stats(void) {
    int i;
    for (i = 0; i < word_count; i++) {
        printf("%d: %s\n", words[i].count, words[i].word);
    }
}

int main(void) {
    srand(time(NULL));

    init_words();

    char buffer[MAX_STRING_LENGTH];
    for (int i = 0; i < 100; i++) {
        printf("Enter a word: ");
        fgets(buffer, MAX_STRING_LENGTH, stdin);
        add_word(buffer);
    }

    print_stats();

    return 0;
}