//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordFrequency words[MAX_WORDS];
    int numWords = 0;
    int i;

    file = fopen("input_file.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                strcpy(word, "");
                while (isalpha(line[i])) {
                    strcat(word, tolower(line[i]));
                    i++;
                }
                if (strlen(word) > 0) {
                    if (numWords >= MAX_WORDS) {
                        printf("Error: Maximum number of words exceeded.\n");
                        fclose(file);
                        return 1;
                    }
                    for (i = 0; i < numWords; i++) {
                        if (strcmp(words[i].word, word) == 0) {
                            words[i].count++;
                            break;
                        }
                    }
                    if (i == numWords) {
                        strcpy(words[numWords].word, word);
                        words[numWords].count = 1;
                        numWords++;
                    }
                }
            }
        }
    }

    fclose(file);

    printf("Word\tFrequency\n");
    for (i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}