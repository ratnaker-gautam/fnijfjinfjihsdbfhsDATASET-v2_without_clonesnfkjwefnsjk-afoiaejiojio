//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_WORD_LEN 100
#define STOP_WORDS_SIZE 50
#define MAX_STOP_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} token;

typedef struct {
    char word[MAX_STOP_WORD_LEN];
} stop_word;

stop_word stop_words[STOP_WORDS_SIZE];
token tokens[MAX_TOKENS];

int num_tokens = 0;
int num_stop_words = 0;

void load_stop_words() {
    FILE *fp;
    char line[MAX_STOP_WORD_LEN];
    fp = fopen("stop_words.txt", "r");

    if (fp == NULL) {
        printf("Error: could not open stop_words.txt\n");
        exit(1);
    }

    while (fgets(line, MAX_STOP_WORD_LEN, fp)) {
        strcpy(stop_words[num_stop_words].word, line);
        num_stop_words++;
    }

    fclose(fp);
}

void load_tokens(char *text) {
    char *token;
    char *p;
    int i = 0;

    token = strtok(text, ",.?!:;\"'()[]{}<>");
    while (token!= NULL) {
        strcpy(tokens[i].word, token);
        tokens[i].count = 0;
        i++;

        if (i >= MAX_TOKENS) {
            printf("Error: too many tokens\n");
            exit(1);
        }

        token = strtok(NULL, ",.?!:;\"'()[]{}<>");
    }
}

int is_stop_word(char *word) {
    int i;

    for (i = 0; i < num_stop_words; i++) {
        if (strcmp(word, stop_words[i].word) == 0) {
            return 1;
        }
    }

    return 0;
}

int is_spam(char *text) {
    int i;
    int num_spam_words = 0;

    load_stop_words();
    load_tokens(text);

    for (i = 0; i < num_tokens; i++) {
        if (is_stop_word(tokens[i].word)) {
            continue;
        }

        if (strlen(tokens[i].word) > 5) {
            num_spam_words++;
        }
    }

    if (num_spam_words > (num_tokens / 2)) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    char text[1000];

    printf("Enter text to check for spam:\n");
    fgets(text, sizeof(text), stdin);

    if (is_spam(text)) {
        printf("Spam detected!\n");
    } else {
        printf("No spam detected.\n");
    }

    return 0;
}