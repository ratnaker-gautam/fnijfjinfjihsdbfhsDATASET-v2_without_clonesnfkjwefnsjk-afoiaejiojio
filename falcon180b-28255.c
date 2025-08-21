//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_LENGTH 20

typedef struct {
    char word[MAX_LENGTH];
    int count;
} WordCount;

void initWords(char *filename, WordCount *words) {
    FILE *file;
    char line[MAX_LENGTH];
    char *token;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    for (int i = 0; i < MAX_WORDS; i++) {
        words[i].count = 0;
    }

    while (fgets(line, MAX_LENGTH, file)!= NULL) {
        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            if (strlen(token) <= MAX_LENGTH) {
                strcpy(words[hash(token) % MAX_WORDS].word, token);
                words[hash(token) % MAX_WORDS].count++;
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);
}

int hash(char *word) {
    int sum = 0;
    while (*word) {
        sum += tolower(*word++);
    }
    return sum % MAX_WORDS;
}

void printWords(WordCount *words) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%-20s %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    WordCount words[MAX_WORDS];

    initWords(argv[1], words);

    printWords(words);

    return 0;
}