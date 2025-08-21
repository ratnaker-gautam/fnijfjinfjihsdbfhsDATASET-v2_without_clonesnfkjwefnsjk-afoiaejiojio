//Falcon-180B DATASET v1.0 Category: File handling ; Style: curious
#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
#include<string.h>
#include<stdbool.h>

#define MAX_LINE_LENGTH 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    WordCount words[10];
    int numWords = 0;
    int i;

    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        line[strcspn(line, "\n")] = '\0'; // remove newline character
        int wordCount = 0;
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            if (wordCount >= MAX_WORD_LENGTH) {
                printf("Error: word too long.\n");
                exit(1);
            }
            strcpy(words[numWords].word, token);
            words[numWords].count = 1;
            numWords++;
            wordCount++;
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(file);

    printf("Word count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}