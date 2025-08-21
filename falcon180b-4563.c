//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

struct word_count {
    char word[WORD_LENGTH];
    int count;
};

int compare(const void *a, const void *b) {
    struct word_count *word1 = (struct word_count *) a;
    struct word_count *word2 = (struct word_count *) b;

    return strcmp(word1->word, word2->word);
}

void read_file(FILE *file, struct word_count words[]) {
    char ch;
    int i = 0;

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            words[i].word[0] = toupper(ch);
            words[i].word[1] = '\0';
            i++;
        }
    }
}

void count_words(struct word_count words[], int word_count) {
    int i;

    for (i = 0; i < word_count - 1; i++) {
        if (strcmp(words[i].word, words[i+1].word) == 0) {
            words[i].count += words[i+1].count;
            memmove(&words[i+1], &words[i+2], (word_count - i - 1) * sizeof(struct word_count));
            word_count--;
            i--;
        }
    }
}

void print_word_counts(struct word_count words[], int word_count) {
    int i;

    for (i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    struct word_count words[MAX_WORDS];
    int word_count = 0;

    if (argc!= 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    read_file(file, words);
    fclose(file);

    qsort(words, word_count, sizeof(struct word_count), compare);

    count_words(words, word_count);

    print_word_counts(words, word_count);

    return 0;
}