//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 512
#define MAX_WORDS 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

WordCount words[MAX_WORDS];
int numWords = 0;

void addWord(char* str) {
    int i;
    for(i = 0; i < numWords; i++) {
        if(strcmp(words[i].word, str) == 0) {
            words[i].count++;
            return;
        }
    }
    if(numWords >= MAX_WORDS) {
        printf("Error: Maximum number of words exceeded.\n");
        exit(1);
    }
    strcpy(words[numWords].word, str);
    words[numWords].count = 1;
    numWords++;
}

void displayWords() {
    int i;
    for(i = 0; i < numWords; i++) {
        printf("%s %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char** argv) {
    FILE* file;
    char ch;
    char word[MAX_WORD_LENGTH];
    int inWord = false;
    int wordLength = 0;

    if(argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if(file == NULL) {
        printf("Error: Unable to open file.\n");
        return 1;
    }

    while((ch = fgetc(file))!= EOF) {
        if(isalnum(ch)) {
            if(!inWord) {
                inWord = true;
                word[0] = tolower(ch);
                wordLength = 1;
            } else {
                word[wordLength] = tolower(ch);
                wordLength++;
            }
        } else {
            inWord = false;
            addWord(word);
            wordLength = 0;
        }
    }

    if(inWord) {
        addWord(word);
    }

    fclose(file);

    displayWords();

    return 0;
}