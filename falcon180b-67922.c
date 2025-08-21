//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64
#define MAX_WORD_COUNT 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void add_word(WordCount* word_counts, int count, char word[MAX_WORD_LENGTH]) {
    int i = 0;
    while (i < count && word_counts[i].count > 0) {
        i++;
    }
    if (i < count) {
        strcpy(word_counts[i].word, word);
        word_counts[i].count = 1;
    } else {
        printf("Error: Maximum number of words (%d) reached.\n", MAX_WORD_COUNT);
    }
}

int compare_words(const void* a, const void* b) {
    const WordCount* word1 = (const WordCount*)a;
    const WordCount* word2 = (const WordCount*)b;
    return strcmp(word1->word, word2->word);
}

void print_word_counts(WordCount* word_counts, int count) {
    qsort(word_counts, count, sizeof(WordCount), compare_words);
    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    FILE* log_file = fopen(argv[1], "r");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    WordCount word_counts[MAX_WORD_COUNT];
    int word_count = 0;

    while (fgets(line, MAX_LINE_LENGTH, log_file)!= NULL) {
        char* token = strtok(line, " ");
        while (token!= NULL) {
            if (word_count >= MAX_WORD_COUNT) {
                printf("Error: Maximum number of words (%d) reached.\n", MAX_WORD_COUNT);
                break;
            }
            add_word(word_counts, word_count++, token);
            token = strtok(NULL, " ");
        }
    }

    fclose(log_file);
    print_word_counts(word_counts, word_count);

    return 0;
}