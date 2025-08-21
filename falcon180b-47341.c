//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int is_spam;
} Word;

int main() {
    FILE *file;
    char line[1024];
    int num_words = 0;
    Word words[MAX_WORDS];

    // Load spam words from file
    file = fopen("spam_words.txt", "r");
    if (file == NULL) {
        printf("Error loading spam words file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *word = strtok(line, " \t\n");
        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Maximum number of spam words reached.\n");
                return 1;
            }

            strcpy(words[num_words].word, word);
            words[num_words].is_spam = 1;

            num_words++;

            word = strtok(NULL, " \t\n");
        }
    }

    fclose(file);

    // Read email from user input
    printf("Enter email:\n");
    fgets(line, sizeof(line), stdin);

    // Tokenize email into words
    char *token = strtok(line, " \t\n");
    while (token!= NULL) {
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(token, words[i].word) == 0) {
                // Found a spam word
                printf("Spam detected.\n");
                return 1;
            }
        }

        token = strtok(NULL, " \t\n");
    }

    // No spam words found
    printf("No spam detected.\n");
    return 0;
}