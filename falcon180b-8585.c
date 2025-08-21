//Falcon-180B DATASET v1.0 Category: Text processing ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word {
    char word[MAX_WORD_LENGTH];
    int count;
};

void read_file(FILE *file, struct word *words) {
    char ch;
    bool in_word = false;
    int word_index = 0;

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            if (!in_word) {
                in_word = true;
                strncpy(words[word_index].word, &ch, 1);
                words[word_index].count = 1;
                word_index++;
            } else {
                strncat(words[word_index - 1].word, &ch, 1);
            }
        } else {
            in_word = false;
        }
    }
}

void sort_words(struct word *words) {
    int i, j;
    struct word temp;

    for (i = 0; i < MAX_WORDS - 1; i++) {
        for (j = i + 1; j < MAX_WORDS; j++) {
            if (strcmp(words[i].word, words[j].word) > 0) {
                temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }
}

void print_word_counts(struct word *words) {
    int i;

    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, "")!= 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    FILE *file;
    struct word words[MAX_WORDS];

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    read_file(file, words);

    fclose(file);

    sort_words(words);

    print_word_counts(words);

    return 0;
}