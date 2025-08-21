//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 1000000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void read_file(const char* filename, WordFrequency* word_frequencies) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    char c;
    int word_index = 0;
    bool in_word = false;

    while ((c = fgetc(file))!= EOF) {
        if (isalpha(c)) {
            in_word = true;
        } else if (in_word) {
            in_word = false;

            if (word_index == MAX_NUM_WORDS) {
                printf("Reached maximum number of words\n");
                break;
            }

            int word_length = strlen(word_frequencies[word_index].word);
            if (word_length == MAX_WORD_LENGTH) {
                printf("Reached maximum word length\n");
                break;
            }

            strncat(word_frequencies[word_index].word, &c, 1);
            word_frequencies[word_index].frequency++;
        }
    }

    fclose(file);
}

void print_word_frequencies(WordFrequency* word_frequencies, int num_words) {
    for (int i = 0; i < num_words; i++) {
        if (strlen(word_frequencies[i].word) > 0) {
            printf("%s: %d\n", word_frequencies[i].word, word_frequencies[i].frequency);
        }
    }
}

int main() {
    WordFrequency word_frequencies[MAX_NUM_WORDS];
    memset(word_frequencies, 0, sizeof(word_frequencies));

    printf("Enter the name of the file to read: ");
    scanf("%s", word_frequencies[0].word);

    read_file(word_frequencies[0].word, word_frequencies);

    int num_words = 0;
    for (int i = 0; i < MAX_NUM_WORDS; i++) {
        if (strlen(word_frequencies[i].word) > 0) {
            num_words++;
        }
    }

    printf("Word Frequencies:\n");
    print_word_frequencies(word_frequencies, num_words);

    return 0;
}