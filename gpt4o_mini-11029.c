//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

struct WordCount {
    char word[MAX_WORD_LENGTH];
    int count;
};

void toLowerCase(char *word) {
    for (int i = 0; word[i]; i++) {
        word[i] = tolower((unsigned char)word[i]);
    }
}

int addOrUpdateWord(struct WordCount *words, int *size, const char *newWord) {
    for (int i = 0; i < *size; i++) {
        if (strcmp(words[i].word, newWord) == 0) {
            words[i].count++;
            return *size; // Word already exists, return size
        }
    }
    // New word, add it to the array
    strcpy(words[*size].word, newWord);
    words[*size].count = 1;
    (*size)++;
    return *size;
}

void printWordFrequency(struct WordCount *words, int size) {
    printf("Word Frequency Count:\n");
    for (int i = 0; i < size; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

void processFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open the file");
        return;
    }

    struct WordCount words[MAX_WORDS];
    int size = 0;

    char word[MAX_WORD_LENGTH];
    
    while (fscanf(file, "%99s", word) == 1) {
        // Convert words to lowercase for uniformity
        toLowerCase(word);
        // Strip punctuations from the word
        int length = strlen(word);
        int start = 0, end = length - 1;
        while (start < length && !isalpha((unsigned char)word[start])) start++;
        while (end >= 0 && !isalpha((unsigned char)word[end])) end--;
        if (start <= end) {
            word[end + 1] = '\0'; // Null terminate the stripped word
            addOrUpdateWord(words, &size, word);
        }
    }
    
    fclose(file);
    printWordFrequency(words, size);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    processFile(argv[1]);
    return 0;
}