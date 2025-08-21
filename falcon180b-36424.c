//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 512
#define MAX_WORD_COUNT 1000
#define MAX_CHAR_COUNT 1000000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *file = stdin;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    int wordCount = 0;
    int charCount = 0;
    WordCount wordArray[MAX_WORD_COUNT];

    if (argc > 1) {
        file = fopen(argv[1], "r");
        if (file == NULL) {
            printf("Error: Could not open file.\n");
            return 1;
        }
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        charCount += strlen(line);
        char *token = strtok(line, " \t\r\n\f\v.,?!;:");
        while (token!= NULL) {
            strcpy(word, token);
            for (int i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                }
            }
            bool found = false;
            for (int i = 0; i < wordCount; i++) {
                if (strcmp(wordArray[i].word, word) == 0) {
                    wordArray[i].count++;
                    found = true;
                    break;
                }
            }
            if (!found) {
                if (wordCount >= MAX_WORD_COUNT) {
                    printf("Error: Maximum number of words exceeded.\n");
                    return 1;
                }
                strcpy(wordArray[wordCount].word, word);
                wordArray[wordCount].count = 1;
                wordCount++;
            }
            token = strtok(NULL, " \t\r\n\f\v.,?!;:");
        }
    }

    printf("Total characters: %d\n", charCount);
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", wordArray[i].word, wordArray[i].count);
    }

    return 0;
}