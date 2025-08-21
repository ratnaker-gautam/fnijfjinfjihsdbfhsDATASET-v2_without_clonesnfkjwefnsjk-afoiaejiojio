//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LEN 100
#define MAX_SENTENCE_LEN 1000
#define MAX_LINE_LEN 10000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void initWordCounts(WordCount *wordCounts) {
    for (int i = 0; i < 26; i++) {
        sprintf(wordCounts[i].word, "a%c", 'a' + i);
        wordCounts[i].count = 0;
    }
}

void printWordCounts(WordCount *wordCounts) {
    for (int i = 0; i < 26; i++) {
        if (wordCounts[i].count > 0) {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }
}

int isAlpha(char c) {
    return (c >= 'a' && c <= 'z');
}

int main() {
    FILE *file;
    char line[MAX_LINE_LEN];
    char sentence[MAX_SENTENCE_LEN];
    char word[MAX_WORD_LEN];
    int wordCount = 0;
    int sentenceCount = 0;
    WordCount wordCounts[26];

    initWordCounts(wordCounts);

    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LEN, file)!= NULL) {
        sentenceCount++;
        strcpy(sentence, line);
        char *token = strtok(sentence, " ");
        while (token!= NULL) {
            wordCount++;
            strcpy(word, token);
            bool isValidWord = true;
            for (int i = 0; i < strlen(word); i++) {
                if (!isAlpha(word[i])) {
                    isValidWord = false;
                    break;
                }
            }
            if (isValidWord) {
                int letter = word[0] - 'a';
                if (letter >= 0 && letter < 26) {
                    wordCounts[letter].count++;
                }
            }
            token = strtok(NULL, " ");
        }
    }

    fclose(file);

    printWordCounts(wordCounts);

    printf("Total words: %d\n", wordCount);
    printf("Total sentences: %d\n", sentenceCount);

    return 0;
}