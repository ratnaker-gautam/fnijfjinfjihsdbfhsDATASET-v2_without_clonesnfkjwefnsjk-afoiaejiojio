//Code Llama-13B DATASET v1.0 Category: Spam Detection System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LEN 100
#define MAX_MSG_LEN 500

// Structure to represent a word
typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

// Function to check if a word is a spam word
bool is_spam_word(char *word) {
    if (strcmp(word, "viagra") == 0 || strcmp(word, "buy") == 0 || strcmp(word, "cheap") == 0 || strcmp(word, "sale") == 0) {
        return true;
    }
    return false;
}

// Function to count the number of spam words in a message
int count_spam_words(char *msg) {
    int count = 0;
    char *word = strtok(msg, " ");
    while (word != NULL) {
        if (is_spam_word(word)) {
            count++;
        }
        word = strtok(NULL, " ");
    }
    return count;
}

// Function to check if a message is spam or not
bool is_spam(char *msg) {
    if (count_spam_words(msg) > 2) {
        return true;
    }
    return false;
}

// Main function
int main() {
    char msg[MAX_MSG_LEN];
    printf("Enter the message: ");
    fgets(msg, MAX_MSG_LEN, stdin);
    msg[strcspn(msg, "\n")] = '\0'; // Remove newline character
    if (is_spam(msg)) {
        printf("Spam message detected\n");
    } else {
        printf("Ham message detected\n");
    }
    return 0;
}