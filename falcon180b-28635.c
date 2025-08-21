//Falcon-180B DATASET v1.0 Category: Data mining ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *) a;
    WordFrequency *wordB = (WordFrequency *) b;
    
    if (wordA->frequency > wordB->frequency) {
        return -1;
    } else if (wordA->frequency < wordB->frequency) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char *token;
    WordFrequency words[MAX_WORDS];
    int numWords = 0;
    int i;
    
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening input file\n");
        exit(1);
    }
    
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Maximum number of words reached\n");
                exit(1);
            }
            
            strcpy(words[numWords].word, token);
            words[numWords].frequency = 1;
            numWords++;
            
            token = strtok(NULL, ",.?!;:");
        }
    }
    
    fclose(file);
    
    qsort(words, numWords, sizeof(WordFrequency), compareWords);
    
    printf("Word\tFrequency\n");
    for (i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].frequency);
    }
    
    return 0;
}