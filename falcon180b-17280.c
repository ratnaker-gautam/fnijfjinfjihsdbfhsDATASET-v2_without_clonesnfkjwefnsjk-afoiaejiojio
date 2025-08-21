//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 5000
#define MIN_WORD_LEN 3
#define MAX_WORD_LEN 30

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

Word words[MAX_WORDS];
int numWords = 0;

void initWords() {
    FILE *fp = fopen("words.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open words.txt\n");
        exit(1);
    }
    char line[MAX_WORD_LEN];
    while (fgets(line, MAX_WORD_LEN, fp)!= NULL) {
        char *word = strtok(line, " \n\t\r\f\v");
        while (word!= NULL) {
            int len = strlen(word);
            if (len >= MIN_WORD_LEN && len <= MAX_WORD_LEN) {
                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
            }
            word = strtok(NULL, " \n\t\r\f\v");
        }
    }
    fclose(fp);
}

int isSpam(char *message) {
    int i, j;
    int spamScore = 0;
    for (i = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            for (j = 0; j < numWords; j++) {
                if (strstr(message, words[j].word)!= NULL) {
                    spamScore += words[j].count;
                }
            }
        }
    }
    return spamScore;
}

int main() {
    initWords();
    char message[MAX_WORD_LEN];
    printf("Enter message: ");
    fgets(message, MAX_WORD_LEN, stdin);
    int score = isSpam(message);
    if (score >= 3) {
        printf("Spam detected!\n");
    } else {
        printf("Message is not spam.\n");
    }
    return 0;
}