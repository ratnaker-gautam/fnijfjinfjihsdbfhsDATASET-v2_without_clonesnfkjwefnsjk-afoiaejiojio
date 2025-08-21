//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: Romeo and Juliet
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 20

int wordCount = 0;
char words[MAX_WORDS][WORD_LENGTH];
int frequencies[MAX_WORDS];

void addWord(char* word) {
    int i;
    for (i = 0; i < wordCount; i++) {
        if (strcmp(word, words[i]) == 0) {
            frequencies[i]++;
            return;
        }
    }
    if (wordCount >= MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        return;
    }
    strcpy(words[wordCount], word);
    frequencies[wordCount] = 1;
    wordCount++;
}

void printFrequencies() {
    int i;
    for (i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i], frequencies[i]);
    }
}

int main() {
    char line[100];
    char word[WORD_LENGTH];
    int inWord = 0;
    while (fgets(line, sizeof(line), stdin)!= NULL) {
        int i;
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                if (!inWord) {
                    strcpy(word, "");
                    inWord = 1;
                }
                strcat(word, tolower(line[i]));
            } else {
                inWord = 0;
                addWord(word);
            }
        }
    }
    if (inWord) {
        addWord(word);
    }
    printFrequencies();
    return 0;
}