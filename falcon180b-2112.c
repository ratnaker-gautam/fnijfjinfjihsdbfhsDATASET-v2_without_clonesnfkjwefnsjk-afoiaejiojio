//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void readWords(FILE *file, WordCount words[]) {
    char line[MAX_WORD_LENGTH];
    char *token;
    int i = 0;
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            strcpy(words[i].word, token);
            words[i].count = 1;
            i++;
            if (i == MAX_WORDS) {
                printf("Max number of words reached.\n");
                exit(1);
            }
            token = strtok(NULL, ",.?!;:");
        }
    }
}

void sortWords(WordCount words[]) {
    int i, j;
    char temp[MAX_WORD_LENGTH];
    for (i = 0; i < MAX_WORDS - 1; i++) {
        for (j = i + 1; j < MAX_WORDS; j++) {
            if (strcmp(words[i].word, words[j].word) > 0) {
                strcpy(temp, words[i].word);
                strcpy(words[i].word, words[j].word);
                strcpy(words[j].word, temp);
                words[i].count = words[i].count + words[j].count;
                words[j].count = 0;
            }
        }
    }
}

void printWords(WordCount words[]) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    WordCount words[MAX_WORDS];
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }
    readWords(file, words);
    sortWords(words);
    printWords(words);
    fclose(file);
    return 0;
}