//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void processLine(char* line, WordCount* wordCounts) {
    char* word = strtok(line, ",.!?;:");
    while (word!= NULL) {
        int i;
        for (i = 0; i < MAX_WORDS; i++) {
            if (strcmp(word, wordCounts[i].word) == 0) {
                wordCounts[i].count++;
                break;
            }
        }
        if (i == MAX_WORDS) {
            strncpy(wordCounts[0].word, word, MAX_WORD_LENGTH);
            wordCounts[0].count++;
        }
        word = strtok(NULL, ",.!?;:");
    }
}

void printWordCounts(WordCount* wordCounts) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (wordCounts[i].count > 0) {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }
}

int main() {
    FILE* resumeFile;
    char line[1000];
    WordCount wordCounts[MAX_WORDS];

    resumeFile = fopen("resume.txt", "r");
    if (resumeFile == NULL) {
        printf("Error: could not open resume file.\n");
        exit(1);
    }

    memset(wordCounts, 0, sizeof(wordCounts));

    while (fgets(line, sizeof(line), resumeFile)!= NULL) {
        processLine(line, wordCounts);
    }

    fclose(resumeFile);

    printWordCounts(wordCounts);

    return 0;
}