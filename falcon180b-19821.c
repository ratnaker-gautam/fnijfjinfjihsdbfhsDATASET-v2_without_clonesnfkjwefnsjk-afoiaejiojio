//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_NUM_WORDS 1000
#define MIN_WORD_LENGTH 3

// Function to clean a string by removing all non-alphanumeric characters
void clean_string(char *str) {
    int i, j;
    for (i = 0, j = 0; str[i]!= '\0'; i++) {
        if (isalnum(str[i])) {
            str[j++] = tolower(str[i]);
        }
    }
    str[j] = '\0';
}

// Function to split a string into words
int split_string(char *str, char **words) {
    int num_words = 0;
    char *token = strtok(str, " ");
    while (token!= NULL) {
        words[num_words++] = token;
        token = strtok(NULL, " ");
    }
    return num_words;
}

// Function to compute the frequency of a word in a list of words
int compute_frequency(char *word, char **words, int num_words) {
    int i, freq = 0;
    for (i = 0; i < num_words; i++) {
        if (strcmp(word, words[i]) == 0) {
            freq++;
        }
    }
    return freq;
}

// Function to check if a string is a spam
int is_spam(char *str) {
    int i, num_words;
    char *words[MAX_NUM_WORDS];
    clean_string(str);
    num_words = split_string(str, words);
    for (i = 0; i < num_words; i++) {
        if (compute_frequency(words[i], words, num_words) > 1) {
            return 1;
        }
    }
    return 0;
}

int main() {
    char input[MAX_WORD_LENGTH];
    while (1) {
        printf("Enter a string: ");
        fgets(input, MAX_WORD_LENGTH, stdin);
        if (strcmp(input, "exit") == 0) {
            break;
        }
        if (is_spam(input)) {
            printf("Spam detected!\n");
        } else {
            printf("No spam detected.\n");
        }
    }
    return 0;
}