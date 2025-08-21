//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MIN_WORD_LEN 3
#define MAX_WORD_LEN 30

typedef struct {
    char word[MAX_WORD_LEN + 1];
    int count;
} Word;

int compare_words(const void *a, const void *b) {
    const Word *wa = a;
    const Word *wb = b;
    return strcmp(wa->word, wb->word);
}

int is_spam(const char *text) {
    char *word = strtok(text, ",.?!;:");
    int word_count = 0;
    Word words[MAX_WORDS];

    while (word!= NULL && word_count < MAX_WORDS) {
        int len = strlen(word);
        if (len >= MIN_WORD_LEN && len <= MAX_WORD_LEN) {
            for (int i = 0; i < len; i++) {
                word[i] = tolower(word[i]);
            }
            Word *found = bsearch(word, words, word_count, sizeof(Word), compare_words);
            if (found == NULL) {
                strncpy(found->word, word, MAX_WORD_LEN);
                found->count = 1;
                word_count++;
            } else {
                found->count++;
            }
        }
        word = strtok(NULL, ",.?!;:");
    }

    qsort(words, word_count, sizeof(Word), compare_words);

    for (int i = 0; i < word_count; i++) {
        if (words[i].count > 5) {
            return 1;
        }
    }

    return 0;
}

int main() {
    char input[1000];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        if (is_spam(input)) {
            printf("Spam detected!\n");
        } else {
            printf("No spam detected.\n");
        }
    }

    return 0;
}