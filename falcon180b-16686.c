//Falcon-180B DATASET v1.0 Category: Educational ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

int main() {
    char sentence[1000];
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int num_words = 0;
    int i, j;

    printf("Enter a sentence: ");
    fgets(sentence, sizeof(sentence), stdin);

    // Remove newline character
    sentence[strcspn(sentence, "\n")] = '\0';

    // Convert sentence to lowercase
    for (i = 0; i < strlen(sentence); i++) {
        sentence[i] = tolower(sentence[i]);
    }

    // Tokenize sentence into words
    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        strcpy(words[num_words], token);
        num_words++;
        if (num_words >= MAX_WORDS) {
            break;
        }
        token = strtok(NULL, " ");
    }

    // Remove any leading/trailing spaces from words
    for (i = 0; i < num_words; i++) {
        for (j = 0; j < strlen(words[i]); j++) {
            if (isspace(words[i][j])) {
                words[i][j] = '\0';
                break;
            }
        }
    }

    // Print out number of words and the words themselves
    printf("Number of words: %d\n", num_words);
    for (i = 0; i < num_words; i++) {
        printf("%s\n", words[i]);
    }

    return 0;
}