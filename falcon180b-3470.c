//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: Sherlock Holmes
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *w1 = (WordFrequency *) a;
    WordFrequency *w2 = (WordFrequency *) b;

    if (w1->count > w2->count)
        return -1;
    else if (w1->count < w2->count)
        return 1;
    else
        return 0;
}

int main() {
    FILE *file;
    char ch;
    char word[MAX_WORD_LENGTH];
    int wordLength = 0;
    WordFrequency wordFrequencies[MAX_WORD_COUNT];
    int wordCount = 0;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            if (wordLength >= MAX_WORD_LENGTH) {
                printf("Error: Word is too long.\n");
                fclose(file);
                return 1;
            }

            word[wordLength++] = tolower(ch);
        } else if (wordLength > 0) {
            word[wordLength] = '\0';
            wordCount = 0;

            for (int i = 0; i < wordCount; i++) {
                if (strcmp(wordFrequencies[i].word, word) == 0) {
                    wordFrequencies[i].count++;
                    break;
                }
            }

            if (wordCount >= MAX_WORD_COUNT) {
                printf("Error: Too many unique words.\n");
                fclose(file);
                return 1;
            }

            strcpy(wordFrequencies[wordCount].word, word);
            wordFrequencies[wordCount].count = 1;
            wordLength = 0;
            wordCount++;
        } else {
            wordLength = 0;
        }
    }

    fclose(file);

    qsort(wordFrequencies, wordCount, sizeof(WordFrequency), compareWords);

    printf("Word frequencies:\n");

    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].count);
    }

    return 0;
}