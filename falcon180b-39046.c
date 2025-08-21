//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50
#define MIN_WORD_LENGTH 3

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

bool compareWords(const void *a, const void *b) {
    const WordFrequency *wordA = a;
    const WordFrequency *wordB = b;
    return wordA->frequency > wordB->frequency;
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    int numWords = 0;
    int i = 0;
    WordFrequency words[MAX_WORDS];
    
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }
    
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int wordLength = strlen(word);
            if (wordLength >= MIN_WORD_LENGTH && wordLength <= MAX_WORD_LENGTH) {
                if (numWords >= MAX_WORDS) {
                    printf("Error: Maximum number of words reached.\n");
                    return 1;
                }
                strcpy(words[numWords].word, word);
                words[numWords].frequency = 1;
                numWords++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }
    
    fclose(file);
    
    qsort(words, numWords, sizeof(WordFrequency), compareWords);
    
    printf("Top 10 most frequent words:\n");
    for (i = 0; i < numWords && i < 10; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
    
    return 0;
}