//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_words(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void count_words(char *sentence, struct word words[MAX_WORDS]) {
    char *word = strtok(sentence, ",.?!");
    while (word!= NULL) {
        int i;
        for (i = 0; i < MAX_WORDS; i++) {
            if (strcmp(word, words[i].word) == 0) {
                words[i].count++;
                break;
            }
        }
        if (i == MAX_WORDS) {
            strcpy(words[i].word, word);
            words[i].count = 1;
        }
        word = strtok(NULL, ",.?!");
    }
}

void print_word_counts(struct word words[MAX_WORDS]) {
    qsort(words, MAX_WORDS, sizeof(struct word), compare_words);
    for (int i = 0; i < MAX_WORDS; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    char sentence[1000];
    printf("Enter a sentence: ");
    fgets(sentence, sizeof(sentence), stdin);
    struct word words[MAX_WORDS];
    count_words(sentence, words);
    print_word_counts(words);
    return 0;
}