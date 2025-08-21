//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 50

struct word_frequency {
    char word[MAX_WORD_LEN];
    int frequency;
};

int compare_words(const void *a, const void *b) {
    struct word_frequency *word1 = (struct word_frequency *)a;
    struct word_frequency *word2 = (struct word_frequency *)b;
    return strcmp(word1->word, word2->word);
}

void read_file(FILE *file, struct word_frequency *words, int *num_words) {
    char line[MAX_WORD_LEN];
    char *word;
    while (fgets(line, MAX_WORD_LEN, file)!= NULL) {
        word = strtok(line, ",.!?;:\"'");
        while (word!= NULL) {
            int len = strlen(word);
            if (len >= MAX_WORD_LEN) {
                len = MAX_WORD_LEN - 1;
            }
            strncpy(words[*num_words].word, word, len);
            words[*num_words].word[len] = '\0';
            words[*num_words].frequency = 1;
            (*num_words)++;
            word = strtok(NULL, ",.!?;:\"'");
        }
    }
}

void sort_words(struct word_frequency *words, int num_words) {
    qsort(words, num_words, sizeof(struct word_frequency), compare_words);
}

void print_word_frequency(struct word_frequency *words, int num_words) {
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }
    struct word_frequency words[MAX_WORDS];
    int num_words = 0;
    read_file(file, words, &num_words);
    sort_words(words, num_words);
    print_word_frequency(words, num_words);
    fclose(file);
    return 0;
}