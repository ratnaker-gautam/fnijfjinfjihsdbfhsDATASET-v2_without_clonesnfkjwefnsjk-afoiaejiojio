//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000000
#define WORD_SIZE 100

typedef struct {
    char word[WORD_SIZE];
    int count;
} Word;

Word words[MAX_WORDS];
int numWords = 0;

void addWord(char* word) {
    for (int i = 0; i < numWords; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }
    strcpy(words[numWords].word, word);
    words[numWords].count = 1;
    numWords++;
}

void printWords(int num) {
    for (int i = 0; i < num && i < numWords; i++) {
        printf("%s %d\n", words[i].word, words[i].count);
    }
}

int main() {
    char line[1024];
    FILE* file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }
    char word[WORD_SIZE];
    while (fgets(line, 1024, file)!= NULL) {
        char* token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            int len = strlen(token);
            if (len > 0 && isalpha(token[0])) {
                strcpy(word, token);
                addWord(word);
            }
            token = strtok(NULL, ",.?!;:");
        }
    }
    fclose(file);
    printWords(10);
    return 0;
}