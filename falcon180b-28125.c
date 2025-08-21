//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 512
#define MAX_WORD_LEN 32
#define MAX_WORD_COUNT 1000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;
    return strcmp(wordA->word, wordB->word);
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LEN];
    char word[MAX_WORD_LEN];
    WordCount words[MAX_WORD_COUNT];
    int wordCount = 0;

    if (argc!= 2) {
        printf("Usage: %s <logfile>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LEN, file)!= NULL) {
        char *token = strtok(line, " \t\n\r");
        while (token!= NULL) {
            strcpy(word, token);
            for (int i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                }
            }
            if (strlen(word) > 0) {
                int index = 0;
                while (index < wordCount && strcmp(words[index].word, word)!= 0) {
                    index++;
                }
                if (index == wordCount) {
                    if (wordCount >= MAX_WORD_COUNT - 1) {
                        printf("Warning: maximum number of unique words (%d) reached\n", MAX_WORD_COUNT - 1);
                        break;
                    }
                    strcpy(words[wordCount].word, word);
                    words[wordCount].count = 1;
                    wordCount++;
                } else {
                    words[index].count++;
                }
            }
            token = strtok(NULL, " \t\n\r");
        }
    }

    fclose(file);

    qsort(words, wordCount, sizeof(WordCount), compareWords);

    printf("Word count:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%-32s %d\n", words[i].word, words[i].count);
    }

    return 0;
}