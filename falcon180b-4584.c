//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
    float prob_spam;
} Word;

int main() {
    FILE *fp;
    char line[MAX_WORD_LEN];
    char *token;
    Word words[MAX_WORDS];
    int num_words = 0;
    int i;

    fp = fopen("spam_words.txt", "r");
    if (fp == NULL) {
        printf("Error opening spam_words.txt\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LEN, fp)!= NULL) {
        token = strtok(line, " ");
        while (token!= NULL) {
            for (i = 0; i < num_words; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == num_words) {
                strcpy(words[num_words].word, token);
                words[num_words].count = 1;
                num_words++;
                if (num_words >= MAX_WORDS) {
                    printf("Too many spam words\n");
                    exit(1);
                }
            }
            token = strtok(NULL, " ");
        }
    }

    fclose(fp);

    for (i = 0; i < num_words; i++) {
        words[i].prob_spam = (float)words[i].count / num_words;
    }

    char input_line[MAX_WORD_LEN];
    while (fgets(input_line, MAX_WORD_LEN, stdin)!= NULL) {
        token = strtok(input_line, " ");
        float prob_spam = 0;
        while (token!= NULL) {
            for (i = 0; i < num_words; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    prob_spam += words[i].prob_spam;
                    break;
                }
            }
            token = strtok(NULL, " ");
        }
        if (prob_spam >= 0.5) {
            printf("Spam\n");
        } else {
            printf("Not spam\n");
        }
    }

    return 0;
}