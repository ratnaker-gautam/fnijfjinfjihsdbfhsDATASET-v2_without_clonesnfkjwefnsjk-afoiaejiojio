//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LEN 50

struct word_count {
    char word[MAX_WORD_LEN];
    int count;
};

int compare_words(const void *a, const void *b) {
    struct word_count *word1 = (struct word_count *)a;
    struct word_count *word2 = (struct word_count *)b;

    return strcmp(word1->word, word2->word);
}

void read_file(FILE *file, struct word_count words[]) {
    char line[100];
    char *word;

    while (fgets(line, 100, file)!= NULL) {
        word = strtok(line, ",.?!;:");

        while (word!= NULL) {
            int len = strlen(word);

            if (len > MAX_WORD_LEN) {
                len = MAX_WORD_LEN;
            }

            strncpy(words[0].word, word, len);
            words[0].word[len] = '\0';

            if (isalpha(words[0].word[0])) {
                words[0].count++;
            }

            word = strtok(NULL, ",.?!;:");
        }
    }
}

void sort_words(struct word_count words[]) {
    qsort(words, MAX_WORDS, sizeof(struct word_count), compare_words);
}

void print_word_counts(struct word_count words[]) {
    int i;

    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char **argv) {
    FILE *file;
    struct word_count words[MAX_WORDS];

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    read_file(file, words);
    sort_words(words);
    print_word_counts(words);

    fclose(file);

    return 0;
}