//Code Llama-13B DATASET v1.0 Category: Spell checking ; Style: shocked
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 1000

int main() {
    char word[MAX_WORD_LENGTH];
    char correct_word[MAX_WORD_LENGTH];
    int word_count = 0;
    int correct_count = 0;
    int incorrect_count = 0;

    printf("Enter a sentence: ");
    fgets(word, MAX_WORD_LENGTH, stdin);

    while (word[0] != '\0') {
        if (word[strlen(word) - 1] == '\n') {
            word[strlen(word) - 1] = '\0';
        }
        if (word[0] == '\0') {
            break;
        }
        word_count++;

        // Check if word is correct
        if (check_word(word) == 1) {
            correct_count++;
        } else {
            incorrect_count++;
        }

        printf("Enter a word: ");
        fgets(word, MAX_WORD_LENGTH, stdin);
    }

    printf("Correct words: %d\n", correct_count);
    printf("Incorrect words: %d\n", incorrect_count);

    return 0;
}

int check_word(char *word) {
    int i, j;
    int found = 0;
    char word_list[MAX_WORD_COUNT][MAX_WORD_LENGTH] = {
        "hello", "world", "my", "name", "is", "john"
    };

    for (i = 0; i < MAX_WORD_COUNT; i++) {
        if (strcmp(word, word_list[i]) == 0) {
            found = 1;
            break;
        }
    }

    return found;
}