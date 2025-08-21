//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initializeWordCount(WordCount* wordCount) {
    strcpy(wordCount->word, "");
    wordCount->count = 0;
}

void addWord(WordCount* wordCount, char* word) {
    if (strcmp(wordCount->word, word) == 0) {
        wordCount->count++;
    } else {
        strcpy(wordCount->word, word);
        wordCount->count = 1;
    }
}

void printWordCounts(WordCount* wordCounts, int numWords) {
    printf("Word\tCount\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    FILE* file;
    WordCount wordCounts[100];
    int numWords = 0;

    // Open the file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    // Read the file and count the words
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char* word = strtok(line, " ");
        while (word!= NULL) {
            if (strlen(word) > 0) {
                int i;
                for (i = 0; i < numWords; i++) {
                    if (strcmp(wordCounts[i].word, word) == 0) {
                        wordCounts[i].count++;
                        break;
                    }
                }
                if (i == numWords) {
                    initializeWordCount(&wordCounts[numWords]);
                    strcpy(wordCounts[numWords].word, word);
                    numWords++;
                }
            }
            word = strtok(NULL, " ");
        }
    }

    // Print the word counts
    printf("Word Counts:\n");
    printWordCounts(wordCounts, numWords);

    // Close the file
    fclose(file);

    return 0;
}