//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000
#define MAX_WORD_COUNT 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void processLine(char* line, WordCount* wordCounts) {
    char* word = strtok(line, ",.?!;:");
    while (word!= NULL) {
        int len = strlen(word);
        if (len > 0 && isalpha(word[0])) {
            char* cleanedWord = malloc(len+1);
            int i;
            for (i=0; i<len; i++) {
                if (isalpha(word[i])) {
                    cleanedWord[i] = tolower(word[i]);
                } else {
                    cleanedWord[i] = '\0';
                    break;
                }
            }
            cleanedWord[i] = '\0';
            strcpy(wordCounts->word, cleanedWord);
            wordCounts->count++;
        }
        word = strtok(NULL, ",.?!;:");
    }
}

int main() {
    FILE* file;
    char line[MAX_LINE_LENGTH];
    WordCount wordCounts[MAX_WORD_COUNT];
    int numWords = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        processLine(line, &wordCounts[numWords]);
        numWords++;
    }

    printf("Word\tCount\n");
    for (int i=0; i<numWords; i++) {
        printf("%s\t%d\n", wordCounts[i].word, wordCounts[i].count);
    }

    fclose(file);
    return 0;
}