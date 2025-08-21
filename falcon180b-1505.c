//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int is_spam(const char* email);
int count_words(const char* email, WordCount* word_counts);
int main() {
    char email[MAX_WORD_LENGTH];
    printf("Enter an email: ");
    fgets(email, MAX_WORD_LENGTH, stdin);
    if (is_spam(email)) {
        printf("Spam\n");
    } else {
        printf("Not spam\n");
    }
    return 0;
}

int is_spam(const char* email) {
    int num_spam_words = 0;
    WordCount word_counts[MAX_WORDS];
    memset(word_counts, 0, sizeof(word_counts));
    const char* delimiters = " \t\r\n";
    char* token = strtok(email, delimiters);
    while (token!= NULL) {
        int i;
        for (i = 0; i < MAX_WORDS; i++) {
            if (strcmp(token, word_counts[i].word) == 0) {
                word_counts[i].count++;
                break;
            }
        }
        if (i == MAX_WORDS) {
            if (count_words(token, word_counts) > 0) {
                num_spam_words++;
            }
        }
        token = strtok(NULL, delimiters);
    }
    return num_spam_words > 0;
}

int count_words(const char* email, WordCount* word_counts) {
    const char* delimiters = " \t\r\n";
    char* token = strtok(email, delimiters);
    int count = 0;
    while (token!= NULL) {
        int i;
        for (i = 0; i < MAX_WORDS; i++) {
            if (strcmp(token, word_counts[i].word) == 0) {
                word_counts[i].count++;
                break;
            }
        }
        if (i == MAX_WORDS) {
            strncpy(word_counts[count].word, token, MAX_WORD_LENGTH);
            word_counts[count].word[MAX_WORD_LENGTH - 1] = '\0';
            word_counts[count].count = 1;
            count++;
        }
        token = strtok(NULL, delimiters);
    }
    return count;
}