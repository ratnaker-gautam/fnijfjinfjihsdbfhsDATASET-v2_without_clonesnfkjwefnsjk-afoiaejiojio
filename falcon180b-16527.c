//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void readWordsFromFile(FILE *file, WordFrequency words[]) {
    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *word = strtok(line, " \n\t\r\f\v.,?!;:\"'");
        while (word!= NULL) {
            int i;
            for (i = 0; i < strlen(word); i++) {
                word[i] = tolower(word[i]);
            }
            WordFrequency *found = NULL;
            for (i = 0; i < MAX_WORDS; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    found = &words[i];
                    break;
                }
            }
            if (found == NULL) {
                if (i >= MAX_WORDS) {
                    printf("Error: Maximum number of words reached.\n");
                    exit(1);
                }
                strcpy(words[i].word, word);
                words[i].frequency = 1;
            } else {
                found->frequency++;
            }
            word = strtok(NULL, " \n\t\r\f\v.,?!;:\"'");
        }
    }
}

void printWordFrequencies(WordFrequency words[]) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].frequency > 0) {
            printf("%s: %d\n", words[i].word, words[i].frequency);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }
    WordFrequency words[MAX_WORDS];
    readWordsFromFile(file, words);
    fclose(file);
    printWordFrequencies(words);
    return 0;
}