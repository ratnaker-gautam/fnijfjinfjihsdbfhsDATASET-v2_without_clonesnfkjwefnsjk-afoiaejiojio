//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

Word words[MAX_WORDS];
int numWords = 0;

void addWord(char* word) {
    int i;
    for(i = 0; i < numWords; i++) {
        if(strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }
    if(numWords >= MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }
    strcpy(words[numWords].word, word);
    words[numWords].count = 1;
    numWords++;
}

void printWords() {
    int i;
    for(i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char* argv[]) {
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    FILE* file;
    int i;

    if(argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if(file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    while(fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        int inWord = 0;
        for(i = 0; i < strlen(line); i++) {
            if(isalpha(line[i])) {
                inWord = 1;
            } else if(inWord) {
                line[i] = '\0';
                strcpy(word, &line[i+1]);
                addWord(word);
                inWord = 0;
            }
        }
        if(inWord) {
            strcpy(word, &line[strlen(line)-1]);
            addWord(word);
        }
    }

    fclose(file);
    printWords();

    return 0;
}