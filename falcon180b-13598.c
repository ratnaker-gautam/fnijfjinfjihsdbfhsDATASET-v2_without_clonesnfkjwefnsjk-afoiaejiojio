//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    char filename[MAX_WORD_LENGTH];
    int num_words;
    WordCount words[MAX_WORDS];
} EBook;

bool is_word(char c) {
    return isalpha(c);
}

void add_word(EBook *ebook, char *word) {
    int i;
    for (i = 0; i < ebook->num_words; i++) {
        if (strcmp(ebook->words[i].word, word) == 0) {
            ebook->words[i].count++;
            return;
        }
    }
    if (ebook->num_words >= MAX_WORDS) {
        printf("Error: too many words in ebook\n");
        exit(1);
    }
    strcpy(ebook->words[ebook->num_words].word, word);
    ebook->words[ebook->num_words].count = 1;
    ebook->num_words++;
}

void print_word_counts(EBook *ebook) {
    int i;
    for (i = 0; i < ebook->num_words; i++) {
        printf("%s: %d\n", ebook->words[i].word, ebook->words[i].count);
    }
}

int main() {
    char filename[MAX_WORD_LENGTH];
    printf("Enter ebook filename: ");
    scanf("%s", filename);

    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open ebook file\n");
        exit(1);
    }

    EBook ebook;
    ebook.filename[0] = '\0';
    ebook.num_words = 0;

    char word[MAX_WORD_LENGTH];
    while (fscanf(fp, "%s", word)!= EOF) {
        add_word(&ebook, word);
    }

    fclose(fp);

    printf("Word counts for %s:\n", ebook.filename);
    print_word_counts(&ebook);

    return 0;
}