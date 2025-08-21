//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_LINE_LENGTH 1000
#define MAX_NUM_WORDS 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char* argv[]) {
    FILE* inputFile;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount words[MAX_NUM_WORDS];
    int numWords = 0;
    int i;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, inputFile)!= NULL) {
        char* token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            if (strlen(token) > 0) {
                strcpy(word, token);
                for (i = 0; i < strlen(word); i++) {
                    if (!isalpha(word[i])) {
                        word[i] = '\0';
                    }
                }
                i = 0;
                while (i < numWords && strcmp(words[i].word, word)!= 0) {
                    i++;
                }
                if (i == numWords) {
                    if (numWords >= MAX_NUM_WORDS) {
                        printf("Error: Too many unique words\n");
                        fclose(inputFile);
                        return 1;
                    }
                    strcpy(words[numWords].word, word);
                    words[numWords].count = 1;
                    numWords++;
                } else {
                    words[i].count++;
                }
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    printf("Word Count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}