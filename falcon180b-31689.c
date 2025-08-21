//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

typedef struct {
    char *word;
    int count;
} WordCount;

void process_line(char *line, WordCount *word_counts) {
    char *token = strtok(line, " ");
    while (token!= NULL) {
        int i;
        for (i = 0; i < MAX_WORD_LENGTH; i++) {
            if (isalnum(token[i])) {
                break;
            }
        }
        if (i == MAX_WORD_LENGTH) {
            continue;
        }
        char word[MAX_WORD_LENGTH];
        strncpy(word, token, i);
        word[i] = '\0';
        WordCount *word_count = NULL;
        for (i = 0; i < MAX_WORD_LENGTH; i++) {
            if (isalnum(word[i])) {
                break;
            }
        }
        if (i == MAX_WORD_LENGTH) {
            continue;
        }
        for (i = 0; i < MAX_WORD_LENGTH; i++) {
            word[i] = tolower(word[i]);
        }
        word_count = (WordCount *)malloc(sizeof(WordCount));
        if (word_count == NULL) {
            exit(1);
        }
        strcpy(word_count->word, word);
        word_count->count = 1;
        WordCount *existing_word_count = NULL;
        for (i = 0; i < MAX_LINE_LENGTH/MAX_WORD_LENGTH; i++) {
            if (strcmp(word_count->word, word_counts[i].word) == 0) {
                existing_word_count = &word_counts[i];
                break;
            }
        }
        if (existing_word_count == NULL) {
            word_counts[i] = *word_count;
        } else {
            existing_word_count->count++;
        }
        token = strtok(NULL, " ");
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage:./program <filename>\n");
        return 1;
    }
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }
    char line[MAX_LINE_LENGTH];
    WordCount word_counts[MAX_LINE_LENGTH/MAX_WORD_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        process_line(line, word_counts);
    }
    fclose(fp);
    printf("Word Counts:\n");
    for (int i = 0; i < MAX_LINE_LENGTH/MAX_WORD_LENGTH; i++) {
        if (word_counts[i].count > 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
    return 0;
}