//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    const WordCount *wordA = a;
    const WordCount *wordB = b;
    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *file;
    char ch;
    char word[MAX_WORD_LENGTH];
    int wordCount = 0;
    WordCount words[MAX_NUM_WORDS];

    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            word[0] = tolower(ch);
            int i = 1;
            while ((ch = fgetc(file))!= EOF && isalnum(ch)) {
                if (i >= MAX_WORD_LENGTH) {
                    printf("Error: word is too long.\n");
                    exit(1);
                }
                word[i++] = tolower(ch);
            }
            word[i] = '\0';

            for (int j = 0; j < wordCount; j++) {
                if (strcmp(word, words[j].word) == 0) {
                    words[j].count++;
                    break;
                }
            }

            if (wordCount >= MAX_NUM_WORDS) {
                printf("Error: too many words.\n");
                exit(1);
            }

            strcpy(words[wordCount].word, word);
            words[wordCount].count = 1;
            wordCount++;
        }
    }

    qsort(words, wordCount, sizeof(WordCount), compareWords);

    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    fclose(file);
    return 0;
}