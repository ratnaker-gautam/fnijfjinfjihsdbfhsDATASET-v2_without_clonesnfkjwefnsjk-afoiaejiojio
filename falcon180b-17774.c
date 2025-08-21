//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

struct word {
    char word[MAX_WORD_LEN];
    bool is_correct;
};

void load_words(struct word *words, int num_words) {
    // load words from a file or hardcode them here
    for (int i = 0; i < num_words; i++) {
        strcpy(words[i].word, "hello");
        words[i].is_correct = true;
    }
}

int main() {
    char input[1000];
    struct word words[MAX_WORDS];
    int num_words = 0;

    // load words from a file or hardcode them here
    load_words(words, num_words);

    // get input from user
    printf("Enter text to check:\n");
    fgets(input, 1000, stdin);

    // tokenize input
    char *token = strtok(input, " ");
    while (token!= NULL) {
        // check if token is a valid word
        bool found_word = false;
        for (int i = 0; i < num_words; i++) {
            if (strcmp(token, words[i].word) == 0) {
                found_word = true;
                break;
            }
        }

        // if token is not a valid word, print error message and exit
        if (!found_word) {
            printf("Error: \"%s\" is not a valid word.\n", token);
            exit(1);
        }

        // get next token
        token = strtok(NULL, " ");
    }

    // print success message and exit
    printf("No spelling errors found.\n");
    return 0;
}