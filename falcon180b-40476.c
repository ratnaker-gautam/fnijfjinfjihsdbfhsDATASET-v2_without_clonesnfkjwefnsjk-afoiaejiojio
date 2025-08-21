//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void addWord(WordCount* wordCounts, int count, char word[MAX_WORD_LENGTH]) {
    int i;
    for (i = 0; i < count; i++) {
        strcat(word, " ");
    }
    strcat(word, "\n");
    printf("%s", word);
}

int main() {
    FILE* file;
    char ch;
    char word[MAX_WORD_LENGTH];
    WordCount wordCounts[MAX_WORDS];
    int wordCount = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Unable to open input file.\n");
        return 1;
    }

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            word[0] = tolower(ch);
            int j = 1;
            while ((ch = fgetc(file))!= EOF && isalnum(ch)) {
                if (j >= MAX_WORD_LENGTH) {
                    break;
                }
                word[j++] = tolower(ch);
            }
            word[j] = '\0';

            int found = 0;
            for (int i = 0; i < wordCount; i++) {
                if (strcmp(wordCounts[i].word, word) == 0) {
                    wordCounts[i].count++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                strcpy(wordCounts[wordCount].word, word);
                wordCounts[wordCount].count = 1;
                wordCount++;
            }
        }
    }

    fclose(file);

    printf("Word Count:\n");
    for (int i = 0; i < wordCount; i++) {
        addWord(wordCounts, wordCounts[i].count, wordCounts[i].word);
    }

    return 0;
}