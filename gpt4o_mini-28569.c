//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int is_valid_word_char(char c) {
    return isalnum(c) || c == '\''; // Include apostrophe for words like 'don't'
}

void add_word(WordCount *words, int *word_count, const char *word) {
    for (int i = 0; i < *word_count; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }
    strcpy(words[*word_count].word, word);
    words[*word_count].count = 1;
    (*word_count)++;
}

void process_file(const char *file_name) {
    FILE *file = fopen(file_name, "r");
    if (!file) {
        perror("Could not open file");
        return;
    }

    WordCount words[MAX_WORDS];
    int word_count = 0;
    char buffer[MAX_WORD_LENGTH];
    int index = 0;

    while (1) {
        char c = fgetc(file);
        if (feof(file)) {
            if (index > 0) {
                buffer[index] = '\0';
                to_lowercase(buffer);
                add_word(words, &word_count, buffer);
            }
            break;
        }

        if (is_valid_word_char(c)) {
            buffer[index++] = c;
        } else {
            if (index > 0) {
                buffer[index] = '\0';
                to_lowercase(buffer);
                add_word(words, &word_count, buffer);
                index = 0; // Reset index after adding word
            }
        }
    }

    fclose(file);

    printf("Word Frequency Count:\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    process_file(argv[1]);
    return 0;
}