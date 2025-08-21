//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000
#define MAX_LINE_LENGTH 500

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare(const void *a, const void *b) {
    WordCount *word1 = (WordCount *)a;
    WordCount *word2 = (WordCount *)b;
    return word2->count - word1->count;
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    char *token;
    int numWords = 0;
    int numLines = 0;
    WordCount words[MAX_WORDS];

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        numLines++;
        token = strtok(line, " \t\n\r\f,.?!;:");
        while (token!= NULL) {
            strcpy(word, token);
            for (int i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                }
            }
            if (strlen(word) > 0) {
                for (int i = 0; i < numWords; i++) {
                    if (strcmp(words[i].word, word) == 0) {
                        words[i].count++;
                        break;
                    }
                }
                if (numWords == MAX_WORDS) {
                    printf("Error: Too many unique words.\n");
                    fclose(file);
                    return 1;
                }
                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
            }
            token = strtok(NULL, " \t\n\r\f,.?!;:");
        }
    }

    fclose(file);

    qsort(words, numWords, sizeof(WordCount), compare);

    printf("Total number of lines: %d\n", numLines);
    printf("Total number of words: %d\n", numWords);
    printf("Word\t\tCount\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}