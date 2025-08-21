//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} word_t;

void read_file(FILE *file, word_t words[MAX_WORDS]) {
    char ch;
    int i = 0;
    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            words[i].word[words[i].frequency] = tolower(ch);
            words[i].frequency++;
        } else if (words[i].frequency > 0) {
            words[i].word[words[i].frequency] = '\0';
            i++;
            if (i >= MAX_WORDS) {
                break;
            }
        }
    }
    if (i > 0 && words[i - 1].frequency > 0) {
        words[i - 1].word[words[i - 1].frequency] = '\0';
    }
}

void sort_words(word_t words[MAX_WORDS]) {
    for (int i = 0; i < MAX_WORDS - 1; i++) {
        for (int j = i + 1; j < MAX_WORDS; j++) {
            if (strcmp(words[i].word, words[j].word) > 0) {
                word_t temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }
}

void print_word_frequencies(word_t words[MAX_WORDS]) {
    for (int i = 0; i < MAX_WORDS && words[i].frequency > 0; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'.\n", argv[1]);
        return 1;
    }

    word_t words[MAX_WORDS];
    read_file(file, words);
    fclose(file);

    sort_words(words);
    print_word_frequencies(words);

    return 0;
}