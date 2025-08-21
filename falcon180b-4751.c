//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

bool isWord(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        if (!isalpha(str[i])) {
            return false;
        }
    }
    return true;
}

void readFile(FILE *file, WordCount words[], int *numWords) {
    char line[MAX_WORD_LENGTH];
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.!?;:");
        while (token!= NULL) {
            if (isWord(token)) {
                int index = 0;
                while (index < *numWords && strcmp(words[index].word, token)!= 0) {
                    index++;
                }
                if (index == *numWords) {
                    if (*numWords == MAX_NUM_WORDS) {
                        printf("Error: Maximum number of words reached.\n");
                        exit(1);
                    }
                    strcpy(words[*numWords].word, token);
                    (*numWords)++;
                }
                words[index].count++;
            }
            token = strtok(NULL, ",.!?;:");
        }
    }
}

void printWords(WordCount words[], int numWords) {
    printf("Word\tCount\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Error: Please provide a file name.\n");
        exit(1);
    }
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: File not found.\n");
        exit(1);
    }
    WordCount words[MAX_NUM_WORDS];
    int numWords = 0;
    readFile(file, words, &numWords);
    fclose(file);
    printWords(words, numWords);
    return 0;
}