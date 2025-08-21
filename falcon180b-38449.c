//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void readWords(FILE *file, WordFrequency *words) {
    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int i, j;
            for (i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                    break;
                }
            }
            for (j = 0; j < strlen(word); j++) {
                word[j] = tolower(word[j]);
            }
            int index = hash(word);
            if (words[index].word[0] == '\0') {
                strcpy(words[index].word, word);
                words[index].count = 1;
            } else if (strcmp(words[index].word, word) == 0) {
                words[index].count++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }
}

int hash(char *word) {
    int sum = 0;
    int i;
    for (i = 0; i < strlen(word); i++) {
        sum += word[i];
    }
    return sum % MAX_WORDS;
}

void printWords(WordFrequency *words) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].word[0]!= '\0') {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    FILE *file;
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }
    WordFrequency words[MAX_WORDS];
    readWords(file, words);
    printWords(words);
    fclose(file);
    return 0;
}