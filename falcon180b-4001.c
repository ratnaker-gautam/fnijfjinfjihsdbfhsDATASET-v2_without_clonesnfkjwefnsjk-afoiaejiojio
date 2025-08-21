//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50
#define THRESHOLD 0.5

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_strings(const void *a, const void *b) {
    return strcmp(*(char *const *)a, *(char *const *)b);
}

int is_spam(struct word_count words[], int num_words, char *message) {
    int i, j, k, word_index;
    double spam_probability = 0.0;

    for (i = 0; i < num_words; i++) {
        word_index = -1;
        for (j = 0; j < MAX_WORDS; j++) {
            if (strcmp(words[j].word, message) == 0) {
                word_index = j;
                break;
            }
        }

        if (word_index!= -1) {
            words[word_index].count++;
        } else {
            for (k = 0; k < MAX_WORDS; k++) {
                if (strcmp(words[k].word, message) == 0) {
                    break;
                }
            }

            if (k == MAX_WORDS) {
                strcpy(words[j].word, message);
                words[j].count = 1;
            }
        }
    }

    for (i = 0; i < num_words; i++) {
        if (words[i].count > 0) {
            spam_probability += log((double)num_words / words[i].count);
        }
    }

    return spam_probability >= THRESHOLD;
}

int main() {
    FILE *fp;
    char ch;
    char message[MAX_WORD_LENGTH];
    int message_length = 0;
    struct word_count words[MAX_WORDS];
    int num_words = 0;

    srand(time(NULL));

    fp = fopen("spam_words.txt", "r");

    if (fp == NULL) {
        printf("Error opening spam_words.txt\n");
        exit(1);
    }

    while ((ch = fgetc(fp))!= EOF) {
        if (num_words >= MAX_WORDS) {
            break;
        }

        if (isalpha(ch)) {
            message[message_length++] = tolower(ch);
        } else {
            if (message_length > 0) {
                message[message_length] = '\0';
                strcpy(words[num_words].word, message);
                words[num_words].count = 0;
                num_words++;
                message_length = 0;
            }
        }
    }

    if (message_length > 0) {
        message[message_length] = '\0';
        strcpy(words[num_words].word, message);
        words[num_words].count = 0;
        num_words++;
    }

    fclose(fp);

    qsort(words, num_words, sizeof(struct word_count), compare_strings);

    printf("Enter message to check for spam:\n");
    fgets(message, MAX_WORD_LENGTH, stdin);

    if (is_spam(words, num_words, message)) {
        printf("Message is spam\n");
    } else {
        printf("Message is not spam\n");
    }

    return 0;
}