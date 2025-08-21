//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: modular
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

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int isWordCharacter(char c) {
    return isalpha(c) || c == '\''; // Include apostrophes for contractions
}

void addWordCount(WordCount *wordCount, int *uniqueWords, char *word) {
    for (int i = 0; i < *uniqueWords; i++) {
        if (strcmp(wordCount[i].word, word) == 0) {
            wordCount[i].count++;
            return;
        }
    }
    
    if (*uniqueWords < MAX_WORDS) {
        strcpy(wordCount[*uniqueWords].word, word);
        wordCount[*uniqueWords].count = 1;
        (*uniqueWords)++;
    }
}

void processFile(FILE *file, WordCount *wordCount, int *uniqueWords) {
    char word[MAX_WORD_LENGTH];
    int index = 0;
    int c;

    while ((c = fgetc(file)) != EOF) {
        if (isWordCharacter(c)) {
            word[index++] = c;
        } else {
            if (index > 0) {
                word[index] = '\0';
                toLowerCase(word);
                addWordCount(wordCount, uniqueWords, word);
                index = 0;
            }
        }
    }

    // Process the last word if the file did not end with a non-word character
    if (index > 0) {
        word[index] = '\0';
        toLowerCase(word);
        addWordCount(wordCount, uniqueWords, word);
    }
}

int compare(const void *a, const void *b) {
    WordCount *wordCountA = (WordCount *)a;
    WordCount *wordCountB = (WordCount *)b;
    return wordCountB->count - wordCountA->count; // Sort by count descending
}

void printWordCounts(WordCount *wordCount, int uniqueWords) {
    printf("Word Frequency:\n");
    for (int i = 0; i < uniqueWords; i++) {
        printf("%s: %d\n", wordCount[i].word, wordCount[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Could not open file");
        return EXIT_FAILURE;
    }

    WordCount wordCount[MAX_WORDS] = {0};
    int uniqueWords = 0;

    processFile(file, wordCount, &uniqueWords);
    fclose(file);

    qsort(wordCount, uniqueWords, sizeof(WordCount), compare);
    printWordCounts(wordCount, uniqueWords);

    return EXIT_SUCCESS;
}