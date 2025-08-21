//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 30
#define THRESHOLD 3

struct word_t {
    char word[MAX_WORD_LENGTH];
    int count;
};

int is_spam(char* message) {
    int i, j, k, n, word_count = 0;
    char word[MAX_WORD_LENGTH];
    struct word_t words[MAX_WORDS];

    for (i = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            word[0] = tolower(message[i]);
            j = 1;
            while (isalpha(message[i+j])) {
                strncat(word, &message[i+j], 1);
                j++;
            }
            word[j] = '\0';
            for (k = 0; k < word_count; k++) {
                if (strcmp(word, words[k].word) == 0) {
                    words[k].count++;
                    break;
                }
            }
            if (k == word_count) {
                strcpy(words[word_count].word, word);
                words[word_count].count = 1;
                word_count++;
            }
        }
    }

    for (n = 0; n < word_count; n++) {
        if (words[n].count >= THRESHOLD) {
            return 1;
        }
    }

    return 0;
}

int main() {
    char message[1000];

    printf("Enter message: ");
    fgets(message, sizeof(message), stdin);

    if (is_spam(message)) {
        printf("Message is spam.\n");
    } else {
        printf("Message is not spam.\n");
    }

    return 0;
}