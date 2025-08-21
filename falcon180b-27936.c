//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: Ada Lovelace
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 1000000
#define WORD_LENGTH 20

struct word_count {
    char word[WORD_LENGTH];
    int count;
};

void read_file(FILE* file, struct word_count* word_counts) {
    char ch;
    int i = 0;
    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            word_counts[i].word[0] = tolower(ch);
            word_counts[i].count = 1;
            i++;
        }
    }
    word_counts[i].word[0] = '\0';
}

void sort_words(struct word_count* word_counts) {
    for (int i = 0; i < MAX_WORDS - 1; i++) {
        for (int j = 0; j < MAX_WORDS - i - 1; j++) {
            if (strcmp(word_counts[j].word, word_counts[j + 1].word) > 0) {
                struct word_count temp = word_counts[j];
                word_counts[j] = word_counts[j + 1];
                word_counts[j + 1] = temp;
            }
        }
    }
}

void print_word_counts(struct word_count* word_counts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].word[0]!= '\0') {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    struct word_count word_counts[MAX_WORDS];
    read_file(file, word_counts);
    fclose(file);

    sort_words(word_counts);
    print_word_counts(word_counts);

    return 0;
}