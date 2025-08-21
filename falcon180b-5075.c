//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000
#define MAX_FILE_SIZE 1000000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    WordCount words[MAX_FILE_SIZE];
    int numWords = 0;

    if (argc!= 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *word = strtok(line, " \t\n\r\f\v\a\b");
        while (word!= NULL) {
            int i;
            for (i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                }
            }
            if (strlen(word) > 0) {
                int j;
                for (j = 0; j < numWords; j++) {
                    if (strcmp(word, words[j].word) == 0) {
                        words[j].count++;
                        break;
                    }
                }
                if (j == numWords) {
                    strcpy(words[numWords].word, word);
                    words[numWords].count = 1;
                    numWords++;
                }
            }
            word = strtok(NULL, " \t\n\r\f\v\a\b");
        }
    }

    fclose(file);

    printf("Word Count:\n");
    printf("------------\n");

    for (int i = 0; i < numWords; i++) {
        printf("%-20s %d\n", words[i].word, words[i].count);
    }

    return 0;
}