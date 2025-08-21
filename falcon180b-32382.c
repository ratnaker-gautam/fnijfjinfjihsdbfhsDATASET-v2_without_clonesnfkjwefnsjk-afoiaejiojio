//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

void initWords(Word words[]) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        strcpy(words[i].word, "");
        words[i].count = 0;
    }
}

int compareWords(const void *a, const void *b) {
    Word wordA = *(Word*)a;
    Word wordB = *(Word*)b;

    return strcmp(wordA.word, wordB.word);
}

int isSpam(char* message) {
    FILE* fp = fopen("spam_words.txt", "r");
    char line[MAX_WORD_LEN];
    Word words[MAX_WORDS];
    initWords(words);

    while (fgets(line, MAX_WORD_LEN, fp)!= NULL) {
        if (line[0]!= '#') {
            char* word = strtok(line, " \t\r\n");
            while (word!= NULL) {
                int i;
                for (i = 0; i < MAX_WORDS; i++) {
                    if (strcmp(words[i].word, word) == 0) {
                        words[i].count++;
                        break;
                    }
                }
                if (i == MAX_WORDS) {
                    strcpy(words[0].word, word);
                    words[0].count = 1;
                }
                word = strtok(NULL, " \t\r\n");
            }
        }
    }

    fclose(fp);

    int totalWords = 0;
    int spamWords = 0;

    qsort(words, MAX_WORDS, sizeof(Word), compareWords);

    for (int i = 0; i < MAX_WORDS && words[i].count > 0; i++) {
        totalWords += words[i].count;
        if (words[i].count > 1) {
            spamWords += words[i].count;
        }
    }

    double spamRatio = (double)spamWords / totalWords;

    if (spamRatio > 0.1) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    char message[1000];

    printf("Enter message: ");
    fgets(message, sizeof(message), stdin);

    if (isSpam(message)) {
        printf("Spam detected!\n");
    } else {
        printf("No spam detected.\n");
    }

    return 0;
}