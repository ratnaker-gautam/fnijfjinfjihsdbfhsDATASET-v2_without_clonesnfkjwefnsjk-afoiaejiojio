//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000
#define MAX_WORDS 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

void add_word(WordCount *words, int *total_words, const char *word) {
    for (int i = 0; i < *total_words; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }
    strcpy(words[*total_words].word, word);
    words[*total_words].count = 1;
    (*total_words)++;
}

void print_word_counts(const WordCount *words, int total_words) {
    printf("Word Count Results:\n");
    printf("--------------------\n");
    for (int i = 0; i < total_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

void clean_string(char *str) {
    int j = 0;
    for (int i = 0; str[i]; i++) {
        if (isalpha(str[i]) || str[i] == '\'') {
            str[j++] = str[i];
        } else if (j > 0 && str[j - 1] != ' ') {
            str[j++] = ' '; // Replace non-word characters with space
        }
    }
    str[j] = '\0';
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    WordCount words[MAX_WORDS];
    int total_words = 0;

    while (fgets(line, sizeof(line), file)) {
        clean_string(line);
        char *token = strtok(line, " ");
        while (token != NULL) {
            to_lowercase(token);
            if (strlen(token) > 0) {
                add_word(words, &total_words, token);
            }
            token = strtok(NULL, " ");
        }
    }

    fclose(file);
    print_word_counts(words, total_words);

    return EXIT_SUCCESS;
}