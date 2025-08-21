//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordFrequency;

WordFrequency wordList[MAX_WORDS];
int uniqueWords = 0;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int findWord(char *word) {
    for (int i = 0; i < uniqueWords; i++) {
        if (strcmp(wordList[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

void addWord(char *word) {
    int index = findWord(word);
    
    if (index != -1) {
        wordList[index].count++;
    } else {
        if (uniqueWords < MAX_WORDS) {
            strcpy(wordList[uniqueWords].word, word);
            wordList[uniqueWords].count = 1;
            uniqueWords++;
        } else {
            printf("Exceeded maximum unique word limit! Ignore '%s'\n", word);
        }
    }
}

void printWordFrequencies() {
    printf("\nWord Frequency Count:\n");
    printf("---------------------\n");
    for (int i = 0; i < uniqueWords; i++) {
        printf("%s: %d\n", wordList[i].word, wordList[i].count);
    }
}

int main() {
    char input[1000];
    char word[MAX_WORD_LEN];
    
    printf("Enter text (Ctrl+D to end input):\n");
    
    while (fgets(input, sizeof(input), stdin)) {
        char *ptr = strtok(input, " \n");
        
        while (ptr != NULL) {
            toLowerCase(ptr);
            // Remove punctuation
            int j = 0;
            for (int i = 0; ptr[i]; i++) {
                if (isalpha(ptr[i])) {
                    word[j++] = ptr[i];
                }
            }
            word[j] = '\0';
            
            if (strlen(word) > 0) {
                addWord(word);
            }
            ptr = strtok(NULL, " \n");
        }
    }

    printWordFrequencies();
    
    return 0;
}