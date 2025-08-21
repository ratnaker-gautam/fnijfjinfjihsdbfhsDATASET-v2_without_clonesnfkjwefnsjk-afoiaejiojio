//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

struct word {
    char *word;
    int is_spam;
};

int is_spam(char *word) {
    if (strlen(word) > 5 && strstr(word, "viagra")) {
        return 1;
    } else if (strlen(word) > 5 && strstr(word, "cialis")) {
        return 1;
    } else if (strlen(word) > 5 && strstr(word, "levitra")) {
        return 1;
    } else if (strlen(word) > 5 && strstr(word, "free")) {
        return 1;
    } else if (strlen(word) > 5 && strstr(word, "money")) {
        return 1;
    } else if (strlen(word) > 5 && strstr(word, "earn")) {
        return 1;
    } else if (strlen(word) > 5 && strstr(word, "make")) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    char input[10000];
    char *token;
    struct word words[MAX_WORDS];
    int num_words = 0;

    printf("Enter text to scan for spam: ");
    fgets(input, 10000, stdin);

    token = strtok(input, " \n\r\t.,?!;:");
    while (token!= NULL && num_words < MAX_WORDS) {
        if (strlen(token) > 0 && strlen(token) <= MAX_WORD_LENGTH) {
            words[num_words].word = strdup(token);
            words[num_words].is_spam = is_spam(token);
            num_words++;
        }
        token = strtok(NULL, " \n\r\t.,?!;:");
    }

    printf("Number of words: %d\n", num_words);
    for (int i = 0; i < num_words; i++) {
        if (words[i].is_spam) {
            printf("%s (spam)\n", words[i].word);
        } else {
            printf("%s\n", words[i].word);
        }
    }

    for (int i = 0; i < num_words; i++) {
        free(words[i].word);
    }

    return 0;
}