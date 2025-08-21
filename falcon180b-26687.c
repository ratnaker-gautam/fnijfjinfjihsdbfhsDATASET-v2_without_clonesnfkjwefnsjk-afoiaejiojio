//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 50
#define MAX_LINE_LEN 200
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* wc1 = (const WordCount*)a;
    const WordCount* wc2 = (const WordCount*)b;
    return strcmp(wc1->word, wc2->word);
}

int main() {
    FILE* fp;
    char line[MAX_LINE_LEN];
    char word[MAX_WORD_LEN];
    WordCount words[MAX_NUM_WORDS];
    int numWords = 0;
    int i;

    // Open the log file
    fp = fopen("logfile.txt", "r");
    if (fp == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }

    // Read the log file and count the words
    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        char* p;
        int inWord = 0;
        for (p = line; *p!= '\0'; p++) {
            if (isspace(*p)) {
                if (inWord) {
                    inWord = 0;
                    strcpy(word, "");
                }
            } else {
                if (!inWord) {
                    inWord = 1;
                    strcpy(word, "");
                }
                strcat(word, p);
            }
        }
        if (inWord) {
            strcpy(words[numWords].word, word);
            words[numWords].count = 1;
            numWords++;
        }
    }

    // Sort the words in alphabetical order
    qsort(words, numWords, sizeof(WordCount), compareWords);

    // Print the word count
    printf("Word Count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close the log file
    fclose(fp);

    return 0;
}