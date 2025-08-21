//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int main() {
    FILE *fp;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    Word words[MAX_WORDS];
    int num_words = 0;
    int i, j;

    fp = fopen("spam_words.txt", "r");
    if (fp == NULL) {
        printf("Error opening spam_words.txt\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        for (i = 0; i < strlen(line); i++) {
            word[i] = tolower(line[i]);
        }
        word[i] = '\0';

        for (j = 0; j < num_words; j++) {
            if (strcmp(word, words[j].word) == 0) {
                words[j].count++;
                break;
            }
        }

        if (j == num_words) {
            num_words++;
            strcpy(words[num_words - 1].word, word);
            words[num_words - 1].count = 1;
        }
    }

    fclose(fp);

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening input.txt\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        int is_spam = 0;

        for (i = 0; i < num_words; i++) {
            int found = 0;
            int index = 0;

            while ((index = strstr(line, words[i].word))!= NULL) {
                found = 1;
                index += strlen(words[i].word);
                if (index >= strlen(line)) {
                    break;
                }
            }

            if (found) {
                is_spam = 1;
                break;
            }
        }

        if (is_spam) {
            printf("Spam\n");
        } else {
            printf("Not spam\n");
        }
    }

    fclose(fp);

    return 0;
}