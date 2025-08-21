//Falcon-180B DATASET v1.0 Category: Data mining ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_words(const void *a, const void *b) {
    const struct word_count *wc1 = a;
    const struct word_count *wc2 = b;

    return strcmp(wc1->word, wc2->word);
}

void count_words(char *text) {
    char *word = strtok(text, ",.?!;:");
    int num_words = 0;

    while (word!= NULL) {
        num_words++;
        word = strtok(NULL, ",.?!;:");
    }

    struct word_count *words = malloc(num_words * sizeof(struct word_count));

    word = strtok(text, ",.?!;:");
    int i = 0;

    while (word!= NULL) {
        strcpy(words[i].word, word);
        words[i].count = 1;
        i++;
        word = strtok(NULL, ",.?!;:");
    }

    qsort(words, num_words, sizeof(struct word_count), compare_words);

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    free(words);
}

int main() {
    char text[] = "The quick brown fox jumps over the lazy dog. "
                   "The lazy dog is sleeping. The fox is hungry. "
                   "The dog wakes up and chases the fox away. ";

    count_words(text);

    return 0;
}