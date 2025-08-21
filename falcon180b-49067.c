//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* w1 = a;
    const WordCount* w2 = b;
    if (w1->count > w2->count) {
        return -1;
    } else if (w1->count < w2->count) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE* file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    char line[1000];
    char word[MAX_WORD_LENGTH];
    int wordCount = 0;
    WordCount wordCounts[MAX_WORDS];

    while (fgets(line, sizeof(line), file)!= NULL) {
        char* token = strtok(line, ",.?!-");
        while (token!= NULL) {
            strcpy(word, token);
            for (int i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                }
            }
            if (strlen(word) > 0) {
                int index = 0;
                while (index < wordCount) {
                    if (strcmp(wordCounts[index].word, word) == 0) {
                        wordCounts[index].count++;
                        break;
                    } else {
                        index++;
                    }
                }
                if (index == wordCount) {
                    strcpy(wordCounts[index].word, word);
                    wordCounts[index].count = 1;
                    wordCount++;
                }
            }
            token = strtok(NULL, ",.?!-");
        }
    }

    fclose(file);

    qsort(wordCounts, wordCount, sizeof(WordCount), compareWords);

    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}