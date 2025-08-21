//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct word {
    char word[MAX_WORD_LENGTH];
    int count;
};

void init_words(struct word *words) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].count = 0;
        strcpy(words[i].word, "");
    }
}

int compare_words(const void *a, const void *b) {
    struct word *word1 = (struct word *)a;
    struct word *word2 = (struct word *)b;

    return strcmp(word1->word, word2->word);
}

void count_words(char *sentence, struct word *words) {
    char *token;
    int i;

    token = strtok(sentence, " ");
    while (token!= NULL) {
        i = 0;
        while (i < MAX_WORD_LENGTH && isalnum(token[i])) {
            words[i].word[i] = tolower(token[i]);
            i++;
        }
        words[i].word[i] = '\0';
        words[i].count++;
        i++;

        token = strtok(NULL, " ");
    }
}

void print_word_counts(struct word *words) {
    int i;

    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    char input_text[1000];
    struct word words[MAX_WORDS];

    init_words(words);

    printf("Enter some text:\n");
    fgets(input_text, sizeof(input_text), stdin);

    count_words(input_text, words);
    qsort(words, MAX_WORDS, sizeof(struct word), compare_words);

    printf("Word counts:\n");
    print_word_counts(words);

    return 0;
}