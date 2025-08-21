//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000

typedef struct {
    char word[50];
    int frequency;
} WordFrequency;

void readFile(FILE* file, WordFrequency* wordFrequencies) {
	char line[100];
    while (fgets(line, sizeof(line), file)!= NULL) {
        int lineLength = strlen(line);
        int wordCount = 0;
        char* word = strtok(line, ",.?!-");
        while (word!= NULL) {
            wordCount++;
            WordFrequency* currentWord = wordFrequencies;
            while (currentWord->frequency > 0 && strcmp(currentWord->word, word)!= 0) {
                currentWord++;
            }
            if (currentWord->frequency == 0) {
                strcpy(currentWord->word, word);
                currentWord->frequency = 1;
            } else {
                currentWord->frequency++;
            }
            word = strtok(NULL, ",.?!-");
        }
    }
}

void printWordFrequencies(WordFrequency* wordFrequencies) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (wordFrequencies[i].frequency > 0) {
            printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
        }
    }
}

int main() {
    FILE* file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }
    WordFrequency wordFrequencies[MAX_WORDS];
    readFile(file, wordFrequencies);
    printWordFrequencies(wordFrequencies);
    return 0;
}