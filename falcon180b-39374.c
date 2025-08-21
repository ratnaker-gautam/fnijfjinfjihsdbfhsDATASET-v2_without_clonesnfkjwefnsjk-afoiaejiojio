//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void addWord(Word* wordList, int numWords, char* newWord) {
    int i;
    for(i=0; i<numWords; i++) {
        if(strcmp(wordList[i].word, newWord) == 0) {
            wordList[i].count++;
            return;
        }
    }
    strcpy(wordList[numWords].word, newWord);
    wordList[numWords].count = 1;
    numWords++;
}

void displayWords(Word* wordList, int numWords) {
    int i;
    for(i=0; i<numWords; i++) {
        printf("%s: %d\n", wordList[i].word, wordList[i].count);
    }
}

int main() {
    FILE* ebookFile;
    char ebookText[1000000];
    char wordText[MAX_WORD_LENGTH];
    int numWords = 0;
    Word wordList[MAX_WORDS];

    ebookFile = fopen("example.ebook", "r");
    if(ebookFile == NULL) {
        printf("Error opening ebook file.\n");
        exit(1);
    }

    while(fgets(ebookText, sizeof(ebookText), ebookFile)!= NULL) {
        int i, j;
        for(i=0; i<strlen(ebookText); i++) {
            if(isalpha(ebookText[i])) {
                strcpy(wordText, "");
                j = i;
                while(isalpha(ebookText[j])) {
                    strcat(wordText, ebookText[j]);
                    j++;
                }
                addWord(wordList, numWords, wordText);
            }
        }
    }

    fclose(ebookFile);

    displayWords(wordList, numWords);

    return 0;
}