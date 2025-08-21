//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void read_file(FILE *file, WordFrequency *word_frequency) {
    char ch;
    int in_word = 0;
    int word_length = 0;
    char word[MAX_WORD_LENGTH];

    while ((ch = fgetc(file))!= EOF) {
        if (isspace(ch)) {
            if (in_word) {
                in_word = 0;
                word[word_length] = '\0';
                add_word(word_frequency, word);
            }
        } else {
            if (word_length >= MAX_WORD_LENGTH) {
                printf("Error: Word is too long.\n");
                exit(1);
            }
            word[word_length++] = tolower(ch);
            in_word = 1;
        }
    }

    if (in_word) {
        word[word_length] = '\0';
        add_word(word_frequency, word);
    }
}

void add_word(WordFrequency *word_frequency, char *word) {
    int i;

    for (i = 0; i < word_frequency->count; i++) {
        if (strcmp(word_frequency->word, word) == 0) {
            word_frequency->count++;
            return;
        }
    }

    if (word_frequency->count >= MAX_WORDS) {
        printf("Error: Too many unique words.\n");
        exit(1);
    }

    strcpy(word_frequency->word, word);
    word_frequency->count++;
}

void print_word_frequency(WordFrequency *word_frequency) {
    int i;

    for (i = 0; i < word_frequency->count; i++) {
        printf("%s: %d\n", word_frequency->word, word_frequency->count);
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    WordFrequency word_frequency = { "", 0 };

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    read_file(file, &word_frequency);

    fclose(file);

    print_word_frequency(&word_frequency);

    return 0;
}