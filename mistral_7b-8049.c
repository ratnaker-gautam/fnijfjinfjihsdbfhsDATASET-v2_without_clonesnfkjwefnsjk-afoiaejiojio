//MISTRAL-7B DATASET v1.0 Category: Spam Detection System ; Style: light-weight
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50
#define FILENAME "emails.txt"

typedef struct Word {
    char *word;
    int count;
} Word;

Word words[MAX_WORDS];
int num_words = 0;

void load_words(void) {
    FILE *fp = fopen(FILENAME, "r");
    char line[1024];
    char *token;

    if (fp == NULL) {
        fprintf(stderr, "Error opening file %s\n", FILENAME);
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)) {
        token = strtok(line, " \t\n\r,;:.");
        while (token != NULL) {
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcasecmp(token, words[i].word) == 0) {
                    words[i].count++;
                    goto next_token;
                }
            }
            if (num_words < MAX_WORDS) {
                words[num_words].word = strdup(token);
                words[num_words++].count = 1;
            } else {
                free(token);
                break;
            }
        }
        next_token: {};
        token = strtok(NULL, " \t\n\r,;:.");
    }

    fclose(fp);
}

void process_email(char *email) {
    int i;
    for (i = 0; i < num_words; i++) {
        size_t len = strlen(words[i].word);
        size_t email_len = strlen(email);

        if (email_len - len > 1 && strncasecmp(email + (email_len - len), words[i].word, len) == 0) {
            words[i].count++;
        }
    }
}

void print_results(void) {
    int i;

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    load_words();
    char email[1024];

    while (fgets(email, sizeof(email), stdin)) {
        process_email(email);
    }

    print_results();

    return 0;
}