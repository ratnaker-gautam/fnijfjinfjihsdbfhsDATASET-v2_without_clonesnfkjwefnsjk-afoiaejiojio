//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

WordCount wordList[MAX_WORDS];
int totalWords = 0;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void addWord(const char *word) {
    for (int i = 0; i < totalWords; i++) {
        if (strcmp(wordList[i].word, word) == 0) {
            wordList[i].count++;
            return;
        }
    }
    strcpy(wordList[totalWords].word, word);
    wordList[totalWords].count = 1;
    totalWords++;
}

void processFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }
    
    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%99s", word) == 1) {
        toLowerCase(word);
        addWord(word);
    }
    
    fclose(file);
}

int compareAsc(const void *a, const void *b) {
    return ((WordCount *)a)->count - ((WordCount *)b)->count;
}

int compareDesc(const void *a, const void *b) {
    return ((WordCount *)b)->count - ((WordCount *)a)->count;
}

void displayWords(int ascending) {
    qsort(wordList, totalWords, sizeof(WordCount), ascending ? compareAsc : compareDesc);
    
    printf("\nWord Frequency:\n");
    for (int i = 0; i < totalWords; i++) {
        printf("%s: %d\n", wordList[i].word, wordList[i].count);
    }
}

void showMenu() {
    printf("Word Frequency Analyzer\n");
    printf("1. Display word frequency in ascending order\n");
    printf("2. Display word frequency in descending order\n");
    printf("3. Exit\n");
}

int main() {
    char filename[256];

    printf("Enter the filename to process: ");
    scanf("%255s", filename);
    processFile(filename);
    
    int choice;
    do {
        showMenu();
        printf("Choose an option: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                displayWords(1);
                break;
            case 2:
                displayWords(0);
                break;
            case 3:
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    } while (choice != 3);

    return 0;
}