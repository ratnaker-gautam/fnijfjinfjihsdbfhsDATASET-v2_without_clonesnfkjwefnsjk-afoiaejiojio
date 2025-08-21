//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1000 // maximum size of input string
#define MAX_WORD_SIZE 50 // maximum size of a word

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

int main() {
    char input[MAX_SIZE];
    char *token;
    WordCount word_counts[26]; // assuming only 26 letters in the alphabet
    int i, j, word_length;

    // initialize all word counts to zero
    for (i = 0; i < 26; i++) {
        word_counts[i].count = 0;
    }

    // get input from user
    printf("Enter a string: ");
    fgets(input, MAX_SIZE, stdin);

    // remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // tokenize input string into words
    token = strtok(input, " ");
    while (token!= NULL) {
        // convert word to lowercase
        for (i = 0, j = 0; i < strlen(token); i++) {
            if (isalpha(token[i])) {
                token[j++] = tolower(token[i]);
            }
        }
        token[j] = '\0';

        // update word count for first letter of word
        word_length = strlen(token);
        if (word_length == 1) {
            word_counts[(int)token[0] - 97].count++;
        } else if (word_length > 1) {
            word_counts[(int)token[0] - 97].count++;
            for (i = 1; i < word_length; i++) {
                word_counts[(int)token[i] - 97].count++;
            }
        }

        // get next token
        token = strtok(NULL, " ");
    }

    // print word counts
    printf("Word counts:\n");
    for (i = 0; i < 26; i++) {
        if (word_counts[i].count > 0) {
            printf("%c: %d\n", i + 97, word_counts[i].count);
        }
    }

    return 0;
}