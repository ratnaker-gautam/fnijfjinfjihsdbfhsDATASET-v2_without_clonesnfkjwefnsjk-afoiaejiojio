//Falcon-180B DATASET v1.0 Category: Text processing ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void readFile(FILE *file, char *text) {
    char ch;
    int i = 0;
    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            text[i] = tolower(ch);
            i++;
        }
    }
    text[i] = '\0';
}

void tokenize(char *text, char *words[]) {
    char *token;
    int i = 0;
    token = strtok(text, ",.!?;:");
    while (token!= NULL) {
        if (strlen(token) > 0) {
            strcpy(words[i], token);
            i++;
        }
        token = strtok(NULL, ",.!?;:");
    }
}

void countWords(WordCount counts[], int n, char *words[]) {
    int i;
    for (i = 0; i < n; i++) {
        int found = 0;
        int j;
        for (j = 0; j < n; j++) {
            if (strcmp(words[i], words[j]) == 0) {
                counts[j].count++;
                found = 1;
                break;
            }
        }
        if (!found) {
            strcpy(counts[n].word, words[i]);
            counts[n].count = 1;
            n++;
        }
    }
}

void printCounts(WordCount counts[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("%s: %d\n", counts[i].word, counts[i].count);
    }
}

int main() {
    FILE *file;
    char text[MAX_WORDS * MAX_WORD_LENGTH];
    char *words[MAX_WORDS];
    WordCount counts[MAX_WORDS];
    int n = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    readFile(file, text);
    fclose(file);

    tokenize(text, words);
    countWords(counts, n, words);
    printCounts(counts, n);

    return 0;
}