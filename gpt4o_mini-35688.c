//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000
#define MAX_BUFFER 1024

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;
    return wordB->count - wordA->count; // Sort in descending order
}

void clean_string(char *str) {
    char *p = str;
    while (*p) {
        if (isalpha(*p) || isspace(*p)) {
            p++;
        } else {
            memmove(p, p + 1, strlen(p)); // Remove unwanted characters
        }
    }
}

void add_word(WordCount words[], int *word_count, char *new_word) {
    for (int i = 0; i < *word_count; i++) {
        if (strcasecmp(words[i].word, new_word) == 0) {
            words[i].count++;
            return; // Word already exists, increment count
        }
    }
    // If the word is new, add it to the list
    strcpy(words[*word_count].word, new_word);
    words[*word_count].count = 1;
    (*word_count)++;
}

void summarize_text(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Could not open file %s for reading.\n", filename);
        return;
    }

    WordCount words[MAX_WORDS];
    int word_count = 0;
    char buffer[MAX_BUFFER];

    while (fgets(buffer, MAX_BUFFER, file)) {
        clean_string(buffer);
        char *token = strtok(buffer, " \n");
        while (token) {
            add_word(words, &word_count, token);
            token = strtok(NULL, " \n");
        }
    }
    fclose(file);

    qsort(words, word_count, sizeof(WordCount), compare);

    printf("Summary of %s:\n", filename);
    for (int i = 0; i < word_count && i < 10; i++) { // Display top 10 words
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    
    summarize_text(argv[1]);
    return 0;
}