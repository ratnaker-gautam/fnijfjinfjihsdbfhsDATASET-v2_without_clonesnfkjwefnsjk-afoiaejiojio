//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: intelligent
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

void to_lower_case(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int find_word(WordCount *wordArray, int wordCount, const char *word) {
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(wordArray[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

void add_word(WordCount *wordArray, int *wordCount, const char *word) {
    int index = find_word(wordArray, *wordCount, word);
    if (index != -1) {
        wordArray[index].count++;
    } else {
        if (*wordCount < MAX_WORDS) {
            strcpy(wordArray[*wordCount].word, word);
            wordArray[*wordCount].count = 1;
            (*wordCount)++;
        } else {
            printf("Maximum word count reached. Cannot add more words.\n");
        }
    }
}

void read_file_and_count_words(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        return;
    }

    WordCount wordArray[MAX_WORDS];
    int wordCount = 0;
    char word[MAX_WORD_LENGTH];

    while (fscanf(file, " %99s", word) == 1) {
        to_lower_case(word);
        add_word(wordArray, &wordCount, word);
    }

    fclose(file);

    printf("\nWord Frequency Count:\n");
    printf("----------------------\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", wordArray[i].word, wordArray[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    read_file_and_count_words(argv[1]);

    return EXIT_SUCCESS;
}