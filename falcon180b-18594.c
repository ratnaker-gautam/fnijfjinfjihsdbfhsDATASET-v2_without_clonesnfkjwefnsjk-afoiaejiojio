//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: post-apocalyptic
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 100
#define EBOOK_FILE "ebook.txt"

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int main() {
    FILE* ebook = fopen(EBOOK_FILE, "r");
    char line[MAX_WORD_LEN];
    char* word;
    int numWords = 0;
    WordCount wordCounts[MAX_WORDS];

    if(ebook == NULL) {
        printf("Error: Could not open ebook file.\n");
        return 1;
    }

    while(fgets(line, MAX_WORD_LEN, ebook)!= NULL) {
        numWords += countWords(line, wordCounts);
    }

    fclose(ebook);
    printf("Total words: %d\n", numWords);

    for(int i = 0; i < numWords; i++) {
        if(wordCounts[i].count > 0) {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }

    return 0;
}

int countWords(char* line, WordCount counts[]) {
    int numWords = 0;
    char* word = strtok(line, ",.?!;:");

    while(word!= NULL) {
        int len = strlen(word);
        if(len > 0 && isalpha(word[0])) {
            for(int i = 0; i < numWords; i++) {
                if(strcmp(counts[i].word, word) == 0) {
                    counts[i].count++;
                    break;
                }
            }
            if(numWords < MAX_WORDS - 1) {
                strcpy(counts[numWords].word, word);
                counts[numWords].count = 1;
                numWords++;
            }
        }
        word = strtok(NULL, ",.?!;:");
    }

    return numWords;
}