//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct WordFrequency {
    char word[MAX_WORD_LENGTH];
    int count;
};

void to_lower_case(char *word) {
    for (int i = 0; word[i]; i++) {
        word[i] = tolower((unsigned char) word[i]);
    }
}

int find_word(struct WordFrequency words[], int total_words, char *word) {
    for (int i = 0; i < total_words; i++) {
        if (strcmp(words[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

void print_word_frequencies(struct WordFrequency words[], int total_words) {
    printf("Word Frequencies:\n");
    printf("-----------------\n");
    for (int i = 0; i < total_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int read_words_from_file(const char *filename, struct WordFrequency words[]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file: %s\n", filename);
        return -1;
    }
    
    char buffer[MAX_WORD_LENGTH];
    int total_words = 0;

    while (fscanf(file, "%49s", buffer) != EOF) {
        to_lower_case(buffer);
        int index = find_word(words, total_words, buffer);
        
        if (index != -1) {
            words[index].count++;
        } else {
            if (total_words < MAX_WORDS) {
                strcpy(words[total_words].word, buffer);
                words[total_words].count = 1;
                total_words++;
            } else {
                fprintf(stderr, "Exceeded maximum number of unique words.\n");
                break;
            }
        }
    }

    fclose(file);
    return total_words;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    struct WordFrequency words[MAX_WORDS];
    int total_words = read_words_from_file(argv[1], words);

    if (total_words == -1) {
        return 1;
    }

    print_word_frequencies(words, total_words);
    
    return 0;
}