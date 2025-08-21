//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int wordCompare(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *) a;
    WordFrequency *wordB = (WordFrequency *) b;

    return strcmp(wordA->word, wordB->word);
}

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

bool isValidChar(char c) {
    return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9');
}

void addWord(WordFrequency *words, int *uniqueWords, const char *newWord) {
    for (int i = 0; i < *uniqueWords; i++) {
        if (strcmp(words[i].word, newWord) == 0) {
            words[i].count++;
            return;
        }
    }

    strcpy(words[*uniqueWords].word, newWord);
    words[*uniqueWords].count = 1;
    (*uniqueWords)++;
}

void printWordFrequencies(WordFrequency *words, int uniqueWords) {
    printf("\nWord Frequency Count:\n");
    printf("---------------------\n");
    for (int i = 0; i < uniqueWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

void sortAndPrintFrequencies(WordFrequency *words, int uniqueWords) {
    qsort(words, uniqueWords, sizeof(WordFrequency), wordCompare);
    printWordFrequencies(words, uniqueWords);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file_name>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    WordFrequency words[MAX_WORDS];
    int uniqueWords = 0;

    char buffer[MAX_WORD_LENGTH];
    
    while (fscanf(file, "%99s", buffer) != EOF) {
        char formattedWord[MAX_WORD_LENGTH];
        int j = 0;

        for (int i = 0; buffer[i]; i++) {
            if (isValidChar(buffer[i])) {
                formattedWord[j++] = buffer[i];
            }
        }
        formattedWord[j] = '\0';
        
        toLowerCase(formattedWord);
        if (strlen(formattedWord) > 0) {
            addWord(words, &uniqueWords, formattedWord);
        }
    }

    fclose(file);

    sortAndPrintFrequencies(words, uniqueWords);

    return EXIT_SUCCESS;
}