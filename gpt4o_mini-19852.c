//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: secure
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

// Function prototypes
void to_lowercase(char *word);
void process_text(FILE *file, WordCount *words, int *total_words);
int compare(const void *a, const void *b);
void print_summary(WordCount *words, int total_words);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Failed to open file");
        return 1;
    }

    WordCount words[MAX_WORDS] = {0};
    int total_words = 0;

    process_text(file, words, &total_words);
    fclose(file);

    qsort(words, total_words, sizeof(WordCount), compare);
    print_summary(words, total_words);

    return 0;
}

void to_lowercase(char *word) {
    for (int i = 0; word[i]; i++) {
        word[i] = tolower(word[i]);
    }
}

void process_text(FILE *file, WordCount *words, int *total_words) {
    char word[MAX_WORD_LENGTH];
    while (fscanf(file, " %49s", word) == 1) {
        to_lowercase(word);
        int found = 0;

        for (int i = 0; i < *total_words; i++) {
            if (strcmp(words[i].word, word) == 0) {
                words[i].count++;
                found = 1;
                break;
            }
        }

        if (!found && *total_words < MAX_WORDS) {
            strcpy(words[*total_words].word, word);
            words[*total_words].count = 1;
            (*total_words)++;
        }
    }
}

int compare(const void *a, const void *b) {
    return ((WordCount *)b)->count - ((WordCount *)a)->count;
}

void print_summary(WordCount *words, int total_words) {
    printf("Word Frequency Summary:\n");
    printf("------------------------\n");
    for (int i = 0; i < total_words; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}