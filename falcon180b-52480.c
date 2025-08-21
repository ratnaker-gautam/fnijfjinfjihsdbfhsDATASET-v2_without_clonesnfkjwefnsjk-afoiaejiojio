//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 100

typedef struct {
    char word[WORD_LENGTH];
    int frequency;
} WordFrequency;

void readFile(FILE *file, WordFrequency *wordFrequencies) {
    char line[1024];
    while (fgets(line, sizeof(line), file)!= NULL) {
        int i = 0;
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (strlen(word) > 0) {
                if (isalpha(word[0])) {
                    strcpy(wordFrequencies[i].word, word);
                    wordFrequencies[i].frequency++;
                    i++;
                }
            }
            word = strtok(NULL, ",.?!;:");
        }
    }
}

void sortWords(WordFrequency *wordFrequencies) {
    for (int i = 0; i < MAX_WORDS - 1; i++) {
        for (int j = i + 1; j < MAX_WORDS; j++) {
            if (wordFrequencies[j].frequency > wordFrequencies[i].frequency) {
                WordFrequency temp = wordFrequencies[i];
                wordFrequencies[i] = wordFrequencies[j];
                wordFrequencies[j] = temp;
            }
        }
    }
}

void printWords(WordFrequency *wordFrequencies) {
    for (int i = 0; i < MAX_WORDS && wordFrequencies[i].frequency > 0; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }
    WordFrequency wordFrequencies[MAX_WORDS];
    readFile(file, wordFrequencies);
    fclose(file);
    sortWords(wordFrequencies);
    printWords(wordFrequencies);
    return 0;
}