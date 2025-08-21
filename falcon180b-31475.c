//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void initializeWords(WordFrequency* words) {
    for (int i = 0; i < MAX_WORDS; i++) {
        strcpy(words[i].word, "");
        words[i].count = 0;
    }
}

void addWord(WordFrequency* words, char* word) {
    int wordLength = strlen(word);
    if (wordLength > MAX_WORD_LENGTH) {
        printf("Error: Word too long\n");
        return;
    }
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }
    strcpy(words[0].word, word);
    words[0].count = 1;
}

void sortWords(WordFrequency* words) {
    for (int i = 0; i < MAX_WORDS - 1; i++) {
        for (int j = i + 1; j < MAX_WORDS; j++) {
            if (words[j].count > words[i].count) {
                char temp[MAX_WORD_LENGTH];
                strcpy(temp, words[i].word);
                strcpy(words[i].word, words[j].word);
                strcpy(words[j].word, temp);
                int tempCount = words[i].count;
                words[i].count = words[j].count;
                words[j].count = tempCount;
            }
        }
    }
}

void printWords(WordFrequency* words) {
    printf("Word\tFrequency\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, "")!= 0) {
            printf("%s\t%d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    FILE* file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file\n");
        return 1;
    }
    char word[MAX_WORD_LENGTH];
    WordFrequency words[MAX_WORDS];
    initializeWords(words);
    while (fscanf(file, "%s", word)!= EOF) {
        word[strcspn(word, "\n")] = '\0';
        addWord(words, word);
    }
    fclose(file);
    sortWords(words);
    printWords(words);
    return 0;
}