//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define WORD_LEN 10
#define SPAM_THRESHOLD 0.5

struct word_count {
    char word[WORD_LEN];
    int count;
};

int main() {
    FILE *fp;
    char line[1024];
    char word[WORD_LEN];
    struct word_count words[MAX_WORDS];
    int num_words = 0;
    int i, j;

    fp = fopen("spam_data.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open spam data file.\n");
        exit(1);
    }

    // Read in spam data
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *token = strtok(line, " ");
        while (token!= NULL) {
            strncpy(word, token, WORD_LEN);
            word[WORD_LEN - 1] = '\0';
            for (i = 0; i < num_words; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == num_words) {
                strcpy(words[num_words].word, word);
                words[num_words].count = 1;
                num_words++;
            }
            if (num_words >= MAX_WORDS) {
                break;
            }
            token = strtok(NULL, " ");
        }
    }
    fclose(fp);

    // Read in email to be checked
    fp = fopen("email.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open email file.\n");
        exit(1);
    }

    // Calculate spam probability
    int num_spam_words = 0;
    int total_words = 0;
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *token = strtok(line, " ");
        while (token!= NULL) {
            strncpy(word, token, WORD_LEN);
            word[WORD_LEN - 1] = '\0';
            for (i = 0; i < num_words; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    num_spam_words++;
                    break;
                }
            }
            total_words++;
            token = strtok(NULL, " ");
        }
    }
    fclose(fp);

    double spam_probability = (double)num_spam_words / total_words;

    if (spam_probability >= SPAM_THRESHOLD) {
        printf("Email is spam.\n");
    } else {
        printf("Email is not spam.\n");
    }

    return 0;
}