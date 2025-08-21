//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void to_lowercase(char *str) {
    for(int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int is_separator(char c) {
    return !isalpha(c);
}

void process_text(FILE *file, WordCount *wordCounts, int *wordCount) {
    char line[MAX_LINE_LENGTH];
    
    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " \n");
        while (token) {
            to_lowercase(token);

            if (token[0] != '\0') {
                if (*wordCount == 0) {
                    strcpy(wordCounts[(*wordCount)++].word, token);
                    wordCounts[(*wordCount)-1].count = 1;
                } else {
                    int found = 0;
                    for (int i = 0; i < *wordCount; i++) {
                        if (strcmp(wordCounts[i].word, token) == 0) {
                            wordCounts[i].count++;
                            found = 1;
                            break;
                        }
                    }
                    if (!found) {
                        strcpy(wordCounts[(*wordCount)++].word, token);
                        wordCounts[*wordCount - 1].count = 1;
                    }
                }
            }
            token = strtok(NULL, " \n");
        }
    }
}

int compare(const void *a, const void *b) {
    WordCount *wcA = (WordCount *)a;
    WordCount *wcB = (WordCount *)b;
    return wcB->count - wcA->count;
}

void print_word_counts(WordCount *wordCounts, int wordCount) {
    printf("\nWord Frequency Count:\n");
    printf("----------------------\n");

    for (int i = 0; i < wordCount; i++) {
        printf("%-15s : %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    printf("----------------------\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    WordCount wordCounts[MAX_WORDS];
    int wordCount = 0;

    process_text(file, wordCounts, &wordCount);
    fclose(file);

    qsort(wordCounts, wordCount, sizeof(WordCount), compare);

    print_word_counts(wordCounts, wordCount);

    return EXIT_SUCCESS;
}