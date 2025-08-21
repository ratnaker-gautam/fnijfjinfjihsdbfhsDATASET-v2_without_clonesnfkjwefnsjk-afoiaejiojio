//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *word1 = (WordCount *) a;
    WordCount *word2 = (WordCount *) b;
    return strcmp(word1->word, word2->word);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[1000];
    WordCount words[MAX_WORDS];
    int numWords = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *word = strtok(line, " \t\n\r\f\v,.!?:;\"'()[]{}<>");
        while (word!= NULL) {
            int wordLen = strlen(word);
            if (wordLen < MAX_WORD_LENGTH) {
                WordCount *found = NULL;
                for (int i = 0; i < numWords; i++) {
                    if (strcmp(words[i].word, word) == 0) {
                        found = &words[i];
                        break;
                    }
                }
                if (found == NULL) {
                    if (numWords >= MAX_WORDS) {
                        printf("Too many words. Exiting.\n");
                        fclose(file);
                        return 1;
                    }
                    strcpy(words[numWords].word, word);
                    words[numWords].count = 1;
                    numWords++;
                } else {
                    found->count++;
                }
            }
            word = strtok(NULL, " \t\n\r\f\v,.!?:;\"'()[]{}<>");
        }
    }

    qsort(words, numWords, sizeof(WordCount), compareWords);

    printf("Word Count:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    fclose(file);
    return 0;
}