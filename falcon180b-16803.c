//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 10000
#define MIN_WORD_LEN 3
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int isSpam(char *email) {
    FILE *fp;
    char line[100];
    char *word;
    int spamCount = 0;

    fp = fopen("spamWords.txt", "r");
    if (fp == NULL) {
        printf("Error opening spamWords.txt\n");
        exit(1);
    }

    WordCount words[MAX_WORDS];
    memset(words, 0, sizeof(WordCount) * MAX_WORDS);

    while (fgets(line, sizeof(line), fp)!= NULL) {
        word = strtok(line, " \t\r\n");
        while (word!= NULL) {
            if (strlen(word) >= MIN_WORD_LEN && strlen(word) <= MAX_WORD_LEN) {
                int i;
                for (i = 0; i < MAX_WORDS; i++) {
                    if (strcmp(word, words[i].word) == 0) {
                        words[i].count++;
                        break;
                    }
                }
                if (i == MAX_WORDS) {
                    if (strlen(word) > MAX_WORD_LEN) {
                        printf("Error: Word '%s' is too long\n", word);
                        exit(1);
                    }
                    strcpy(words[i].word, word);
                    words[i].count = 1;
                }
            }
            word = strtok(NULL, " \t\r\n");
        }
    }

    fclose(fp);

    qsort(words, MAX_WORDS, sizeof(WordCount), compareWords);

    while (spamCount < 5 && words[spamCount].count > 0) {
        spamCount++;
    }

    if (spamCount >= 5) {
        printf("Spam\n");
    } else {
        printf("Not spam\n");
    }

    return spamCount;
}

int main() {
    char email[100];

    printf("Enter email: ");
    fgets(email, sizeof(email), stdin);

    int spamCount = isSpam(email);

    return 0;
}