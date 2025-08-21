//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void to_lower_case(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int is_word_char(char c) {
    return isalpha(c) || c == '\'';  // Allow apostrophes for words like "it's"
}

void add_word(WordCount words[], int *total_words, const char *new_word) {
    for (int i = 0; i < *total_words; i++) {
        if (strcmp(words[i].word, new_word) == 0) {
            words[i].count++;
            return;
        }
    }
    strcpy(words[*total_words].word, new_word);
    words[*total_words].count = 1;
    (*total_words)++;
}

void count_words_in_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    WordCount words[MAX_WORDS];
    int total_words = 0;
    char buffer[256];

    while (fgets(buffer, sizeof(buffer), file)) {
        char current_word[MAX_WORD_LENGTH];
        int word_index = 0;

        for (int i = 0; ; i++) {
            char c = buffer[i];
            if (is_word_char(c)) {
                current_word[word_index++] = c;
            } else {
                if (word_index > 0) {
                    current_word[word_index] = '\0';
                    to_lower_case(current_word);
                    add_word(words, &total_words, current_word);
                    word_index = 0;
                }
            }

            if (c == '\0') {
                break;
            }
        }
    }

    fclose(file);

    printf("Total words: %d\n", total_words);
    printf("Word counts:\n");
    for (int i = 0; i < total_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    count_words_in_file(argv[1]);
    
    return EXIT_SUCCESS;
}