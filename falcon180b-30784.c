//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    WordFrequency* wordA = (WordFrequency*)a;
    WordFrequency* wordB = (WordFrequency*)b;

    if(wordA->frequency > wordB->frequency) {
        return -1;
    } else if(wordA->frequency < wordB->frequency) {
        return 1;
    } else {
        return 0;
    }
}

int main(int argc, char* argv[]) {
    if(argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if(file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    WordFrequency words[MAX_WORDS];
    int numWords = 0;

    while(fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char* word = strtok(line, ",.?!;:");
        while(word!= NULL) {
            int i;
            for(i = 0; i < numWords; i++) {
                if(strcmp(word, words[i].word) == 0) {
                    words[i].frequency++;
                    break;
                }
            }
            if(i == numWords) {
                if(numWords >= MAX_WORDS) {
                    printf("Too many words.\n");
                    return 1;
                }
                strcpy(words[numWords].word, word);
                words[numWords].frequency = 1;
                numWords++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    printf("Word frequencies:\n");
    for(int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    fclose(file);
    return 0;
}