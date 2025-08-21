//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH + 1];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    WordCount* wordA = (WordCount*) a;
    WordCount* wordB = (WordCount*) b;

    return strcmp(wordA->word, wordB->word);
}

int main(int argc, char* argv[]) {
    FILE* inputFile;
    char line[1024];
    char word[MAX_WORD_LENGTH + 1];
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;
    int i;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error opening file '%s'.\n", argv[1]);
        return 1;
    }

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        char* token = strtok(line, ",.!?;:\"'()[]{}<>");
        while (token!= NULL) {
            int wordLength = strlen(token);
            if (wordLength > 0 && wordLength <= MAX_WORD_LENGTH) {
                strcpy(word, token);
                for (i = 0; i < wordLength; i++) {
                    if (!isalpha(word[i])) {
                        word[i] = '\0';
                        wordLength = i;
                        break;
                    }
                }
                if (wordLength > 0) {
                    WordCount* wordCount = &wordCounts[numWords];
                    strcpy(wordCount->word, word);
                    wordCount->count = 1;
                    numWords++;
                }
            }
            token = strtok(NULL, ",.!?;:\"'()[]{}<>");
        }
    }

    fclose(inputFile);

    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}