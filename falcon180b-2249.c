//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

Word words[MAX_WORDS];
int num_words = 0;

void add_word(char* str) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(words[i].word, str) == 0) {
            words[i].count++;
            return;
        }
    }
    if (num_words >= MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }
    strcpy(words[num_words].word, str);
    words[num_words].count = 1;
    num_words++;
}

int is_spam(char* email) {
    int i, j, k, count = 0;
    char* word;
    char* tokens[100];
    int num_tokens = 0;

    // Tokenize email into words
    for (i = 0; email[i]!= '\0'; i++) {
        if (isspace(email[i])) {
            tokens[num_tokens++] = strndup(&email[i], 1);
        }
    }

    // Check each word against the list of known spam words
    for (i = 0; i < num_tokens; i++) {
        word = tokens[i];
        for (j = 0; j < num_words; j++) {
            if (strcmp(word, words[j].word) == 0) {
                count++;
                break;
            }
        }
    }

    // Return 1 if the email contains at least one spam word, 0 otherwise
    return count > 0;
}

int main(int argc, char** argv) {
    FILE* fp;
    char line[1024];
    char* email;

    // Read in list of known spam words
    fp = fopen("spam_words.txt", "r");
    if (fp == NULL) {
        printf("Error: Unable to open spam_words.txt.\n");
        exit(1);
    }
    while (fgets(line, sizeof(line), fp)!= NULL) {
        add_word(line);
    }
    fclose(fp);

    // Read in email addresses from stdin
    while (fgets(line, sizeof(line), stdin)!= NULL) {
        email = strtok(line, "\n");
        if (is_spam(email)) {
            printf("SPAM\n");
        } else {
            printf("NOT SPAM\n");
        }
    }

    return 0;
}