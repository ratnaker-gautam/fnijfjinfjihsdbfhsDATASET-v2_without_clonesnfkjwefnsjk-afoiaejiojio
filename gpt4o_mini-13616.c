//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordEntry;

int findWordIndex(WordEntry *words, int wordCount, const char *word) {
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(words[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

void addWord(WordEntry *words, int *wordCount, const char *word) {
    int index = findWordIndex(words, *wordCount, word);
    if (index != -1) {
        words[index].count++;
    } else {
        if (*wordCount < MAX_WORDS) {
            strcpy(words[*wordCount].word, word);
            words[*wordCount].count = 1;
            (*wordCount)++;
        }
    }
}

void printWordFrequencies(WordEntry *words, int wordCount) {
    printf("\nWord Frequencies:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    WordEntry words[MAX_WORDS];
    int wordCount = 0;
    char input[MAX_WORD_LENGTH];
    
    printf("Enter text for data mining (type 'exit' to finish):\n");

    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);
        
        // Remove newline character from the input
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            break;
        }

        // Split input into words
        char *token = strtok(input, " ");
        while (token != NULL) {
            addWord(words, &wordCount, token);
            token = strtok(NULL, " ");
        }
    }

    printWordFrequencies(words, wordCount);

    return 0;
}