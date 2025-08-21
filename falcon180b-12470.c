//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LEN 50

struct word_t {
    char word[MAX_WORD_LEN];
    int count;
};

int compare_words(const void *a, const void *b) {
    struct word_t *word1 = (struct word_t *)a;
    struct word_t *word2 = (struct word_t *)b;

    return strcmp(word1->word, word2->word);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[1024];
    struct word_t words[MAX_WORDS];
    int num_words = 0;

    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            int len = strlen(word);
            if (len > MAX_WORD_LEN) {
                len = MAX_WORD_LEN;
            }
            strncpy(words[num_words].word, word, len);
            words[num_words].word[len] = '\0';
            words[num_words].count = 1;
            num_words++;

            word = strtok(NULL, ",.!?;:");
        }
    }

    qsort(words, num_words, sizeof(struct word_t), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}