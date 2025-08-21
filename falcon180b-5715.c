//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 30

struct word_info {
    char word[MAX_WORD_LEN];
    int count;
};

int is_spam(char *email) {
    FILE *fp;
    char line[1024];
    int spam_count = 0;

    fp = fopen("spam_words.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open spam_words.txt\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *word;
        int i = 0;

        while ((word = strtok(line, " \t\n"))!= NULL) {
            struct word_info *wi = NULL;

            for (int j = 0; j < spam_count; j++) {
                if (strcmp(word, email) == 0) {
                    spam_count++;
                    break;
                }
            }

            if (spam_count >= MAX_WORDS) {
                break;
            }

            if (wi == NULL) {
                wi = malloc(sizeof(struct word_info));
                wi->count = 1;
            } else {
                wi->count++;
            }

            strcpy(wi->word, word);
            spam_count++;
        }
    }

    fclose(fp);

    if (spam_count == 0) {
        printf("Email is not spam.\n");
    } else {
        printf("Email is spam.\n");
    }

    return 0;
}

int main() {
    char email[1024];

    printf("Enter email to check for spam:\n");
    fgets(email, sizeof(email), stdin);

    is_spam(email);

    return 0;
}