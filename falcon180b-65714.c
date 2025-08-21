//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LEN 1000
#define MAX_WORD_LEN 50
#define MAX_SENTENCES 1000
#define MAX_WORDS 10000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *fp;
    char sentence[MAX_SENTENCE_LEN];
    char *token;
    int i, j;
    WordCount words[MAX_WORDS];

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    memset(words, 0, sizeof(WordCount) * MAX_WORDS);

    while (fgets(sentence, MAX_SENTENCE_LEN, fp)!= NULL) {
        token = strtok(sentence, ",.?!;:");
        while (token!= NULL) {
            for (i = 0; i < strlen(token); i++) {
                if (isalpha(token[i])) {
                    token[i] = tolower(token[i]);
                }
            }
            for (j = 0; j < MAX_WORDS; j++) {
                if (strcmp(words[j].word, token) == 0) {
                    words[j].count++;
                    break;
                }
            }
            if (j == MAX_WORDS) {
                if (strcmp(token, "happy") == 0) {
                    printf("Surprised to see you here!\n");
                } else if (strcmp(token, "surprised") == 0) {
                    printf("You look happy today!\n");
                } else {
                    printf("Unknown word: %s\n", token);
                }
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);

    return 0;
}