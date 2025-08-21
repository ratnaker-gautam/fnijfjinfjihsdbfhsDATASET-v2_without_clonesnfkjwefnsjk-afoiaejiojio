//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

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
        if (isalpha(ch)) {
            if (!in_word) {
                in_word = 1;
                word[word_length++] = tolower(ch);
            }
        } else {
            in_word = 0;
            if (word_length > 0) {
                word[word_length] = '\0';
                int i;
                for (i = 0; i < MAX_WORDS; i++) {
                    if (strcmp(word_frequency[i].word, word) == 0) {
                        word_frequency[i].count++;
                        break;
                    }
                }
                if (i == MAX_WORDS) {
                    printf("Error: Maximum number of words reached.\n");
                }
            }
            word_length = 0;
        }
    }

    if (in_word) {
        word[word_length] = '\0';
        int i;
        for (i = 0; i < MAX_WORDS; i++) {
            if (strcmp(word_frequency[i].word, word) == 0) {
                word_frequency[i].count++;
                break;
            }
        }
        if (i == MAX_WORDS) {
            printf("Error: Maximum number of words reached.\n");
        }
    }
}

void print_word_frequency(WordFrequency *word_frequency) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (word_frequency[i].count > 0) {
            printf("%s: %d\n", word_frequency[i].word, word_frequency[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    WordFrequency word_frequency[MAX_WORDS];
    memset(word_frequency, 0, sizeof(word_frequency));

    read_file(file, word_frequency);

    fclose(file);

    print_word_frequency(word_frequency);

    return 0;
}