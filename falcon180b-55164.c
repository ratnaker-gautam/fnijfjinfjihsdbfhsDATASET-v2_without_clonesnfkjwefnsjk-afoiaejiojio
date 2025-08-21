//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void add_word_to_hash(char *word, int count, WordCount *hash, int size) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(hash[i].word, word) == 0) {
            hash[i].count += count;
            return;
        }
    }
    if (i == size) {
        printf("Hash table is full\n");
        exit(1);
    }
    strcpy(hash[i].word, word);
    hash[i].count = count;
}

void print_hash(WordCount *hash, int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%s: %d\n", hash[i].word, hash[i].count);
    }
}

int main() {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount hash[100];
    int size = 0;
    int i;

    // Initialize hash table with empty strings
    for (i = 0; i < 100; i++) {
        strcpy(hash[i].word, "");
        hash[i].count = 0;
    }

    // Open log file
    fp = fopen("logfile.txt", "r");
    if (fp == NULL) {
        printf("Error opening log file\n");
        exit(1);
    }

    // Read lines from log file
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        // Tokenize line into words
        char *token = strtok(line, " ");
        while (token!= NULL) {
            // Convert word to lowercase
            strcpy(word, token);
            for (i = 0; i < strlen(word); i++) {
                word[i] = tolower(word[i]);
            }
            // Add word to hash table
            add_word_to_hash(word, 1, hash, size);
            // Get next token
            token = strtok(NULL, " ");
        }
    }

    // Print hash table
    printf("Word count:\n");
    print_hash(hash, size);

    // Close log file
    fclose(fp);

    return 0;
}