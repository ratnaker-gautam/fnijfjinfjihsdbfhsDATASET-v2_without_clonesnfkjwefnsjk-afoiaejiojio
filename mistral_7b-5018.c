//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: happy
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_LENGTH 50

typedef struct {
    char word[MAX_LENGTH];
    int count;
} word_t;

void toLowerCase(char *str) {
    int i = 0;
    while (str[i] != '\0') {
        if (isupper(str[i])) {
            str[i] = tolower(str[i]);
        }
        i++;
    }
}

int main() {
    word_t words[MAX_WORDS];
    int num_words = 0;
    char line[1000];

    printf("Welcome to the Happy C Word Frequency Counter!\n");
    printf("Please enter lines of text, type \"quit\" when finished.\n");

    while (fgets(line, sizeof(line), stdin) != NULL) {
        toLowerCase(line);
        char *token = strtok(line, " \t,\n.");
        while (token != NULL) {
            int found = 0;
            for (int i = 0; i < num_words; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                if (num_words >= MAX_WORDS) {
                    printf("Too many words! Increase MAX_WORDS.\n");
                    return 1;
                }
                strcpy(words[num_words].word, token);
                words[num_words].count = 1;
                num_words++;
            }
            token = strtok(NULL, " \t,\n.");
        }
    }

    printf("\nWord frequencies:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}