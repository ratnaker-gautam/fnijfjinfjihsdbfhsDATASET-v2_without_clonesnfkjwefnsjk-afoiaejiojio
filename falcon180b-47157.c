//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

struct word_info {
    char word[MAX_WORD_LEN];
    int is_spam;
};

int is_spam(char *word) {
    if (strcasecmp(word, "viagra") == 0 ||
        strcasecmp(word, "cialis") == 0 ||
        strcasecmp(word, "free") == 0 ||
        strcasecmp(word, "earn") == 0 ||
        strcasecmp(word, "money") == 0) {
        return 1;
    }
    return 0;
}

int main() {
    FILE *fp;
    char line[MAX_WORD_LEN];
    char *token;
    struct word_info words[MAX_WORDS];
    int num_words = 0;

    memset(words, 0, sizeof(words));

    fp = fopen("spam_words.txt", "r");
    if (fp == NULL) {
        printf("Error opening spam_words.txt\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, " ");
        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Too many words in spam_words.txt\n");
                exit(1);
            }
            strcpy(words[num_words].word, token);
            words[num_words].is_spam = is_spam(words[num_words].word);
            num_words++;
            token = strtok(NULL, " ");
        }
    }

    fclose(fp);

    fp = fopen("email.txt", "r");
    if (fp == NULL) {
        printf("Error opening email.txt\n");
        exit(1);
    }

    int is_spam_email = 0;
    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, " ");
        while (token!= NULL) {
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcasecmp(token, words[i].word) == 0) {
                    is_spam_email = 1;
                    break;
                }
            }
            if (is_spam_email) {
                break;
            }
            token = strtok(NULL, " ");
        }
    }

    fclose(fp);

    if (is_spam_email) {
        printf("Email is spam\n");
    } else {
        printf("Email is not spam\n");
    }

    return 0;
}