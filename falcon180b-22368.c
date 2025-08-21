//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20
#define SPAM_THRESHOLD 5
#define HAM_THRESHOLD 20

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[1024];
    char *token;
    struct word_count words[MAX_WORDS];
    int num_words = 0;
    int num_spam_words = 0;
    int num_ham_words = 0;
    int i;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        num_words = 0;
        num_spam_words = 0;
        num_ham_words = 0;

        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                break;
            }

            if (strlen(token) > MAX_WORD_LENGTH) {
                token[MAX_WORD_LENGTH - 1] = '\0';
            }

            for (i = 0; i < num_words; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    break;
                }
            }

            if (i == num_words) {
                strcpy(words[num_words].word, token);
                words[num_words].count = 1;
                num_words++;
            }

            token = strtok(NULL, ",.?!;:");
        }

        for (i = 0; i < num_words; i++) {
            if (words[i].count >= SPAM_THRESHOLD) {
                num_spam_words++;
            } else if (words[i].count >= HAM_THRESHOLD) {
                num_ham_words++;
            }
        }

        if (num_spam_words > 0 && num_ham_words == 0) {
            printf("Spam detected in line: %s\n", line);
        }
    }

    fclose(fp);
    return 0;
}