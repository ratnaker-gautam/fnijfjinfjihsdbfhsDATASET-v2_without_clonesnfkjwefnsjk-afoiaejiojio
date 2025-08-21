//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 100
#define MAGIC_NUMBER 7

void check_word(char *word);
void recursive_check(char *sentence);

int main() {
    char sentence[MAX_LENGTH];
    char *word;

    printf("Enter a sentence: ");
    fgets(sentence, MAX_LENGTH, stdin);

    word = sentence;
    recursive_check(word);

    return 0;
}

void check_word(char *word) {
    int i, j, len = strlen(word);
    char *temp;

    // Check for single-letter words
    if (len == 1) {
        if (word[0] >= 'a' && word[0] <= 'z') {
            printf("Word is correct.\n");
            return;
        }
        printf("Word is incorrect. Should be lowercase.\n");
        return;
    }

    // Check for double-letter words
    for (i = 0; i < len - 1; i++) {
        if (word[i] == word[i + 1]) {
            printf("Word contains duplicate letters.\n");
            return;
        }
    }

    // Check for correct order of letters
    for (i = 0; i < len; i++) {
        if (i > 0 && word[i] == word[i - 1]) {
            printf("Word contains repeated letters in the wrong order.\n");
            return;
        }
    }

    // Check for word length
    if (len > MAGIC_NUMBER) {
        printf("Word is too long. Maximum length is %d.\n", MAGIC_NUMBER);
        return;
    }

    // Recursively check each word in the sentence
    for (temp = word; *temp != '\0'; temp++) {
        if (*temp == ' ' || *temp == '\n') {
            // Check for spaces and line breaks
            if (*(temp + 1) == '\0') {
                check_word(temp);
            }
        } else {
            // Check for each letter in the word
            for (j = 0; j < len; j++) {
                if (isalpha(word[j])) {
                    // Check for correct letter case
                    if (word[j] >= 'A' && word[j] <= 'Z') {
                        printf("Word contains uppercase letters. Should be lowercase.\n");
                        return;
                    }
                    // Check for correct letter placement
                    if (j > 0 && word[j] == word[j - 1]) {
                        printf("Word contains repeated letters in the wrong order.\n");
                        return;
                    }
                } else {
                    // Check for non-alpha characters
                    printf("Word contains non-alpha characters. Should be alpha only.\n");
                    return;
                }
            }
        }
    }

    // If we reach this point, the word is correct
    printf("Word is correct.\n");
}

void recursive_check(char *sentence) {
    char *word;

    for (word = sentence; *word != '\0'; word++) {
        if (*word == ' ' || *word == '\n') {
            // Check for spaces and line breaks
            if (*(word + 1) == '\0') {
                check_word(word);
            }
        } else {
            // Check for each letter in the word
            check_word(word);
        }
    }
}