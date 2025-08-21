//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 1000

// Function declarations
void countWords(const char *text);
void letterFrequency(const char *text);
void reverseText(const char *text);

int main() {
    char text[MAX_TEXT_LENGTH];

    printf("Welcome to the Text Processing Program!\n");
    printf("Please enter your text (max %d characters):\n", MAX_TEXT_LENGTH - 1);
    
    // Read the user's input
    fgets(text, MAX_TEXT_LENGTH, stdin);

    // Removing newline character if present
    text[strcspn(text, "\n")] = 0;

    // Process the input text
    countWords(text);
    letterFrequency(text);
    reverseText(text);

    return 0;
}

void countWords(const char *text) {
    int count = 0;
    char *copy = strdup(text);
    char *token = strtok(copy, " \t\n");

    while (token != NULL) {
        count++;
        token = strtok(NULL, " \t\n");
    }

    printf("Number of words in the text: %d\n", count);
    free(copy);
}

void letterFrequency(const char *text) {
    int frequency[26] = {0};
    const char *ptr = text;

    while (*ptr) {
        if (isalpha(*ptr)) {
            char ch = tolower(*ptr);
            frequency[ch - 'a']++;
        }
        ptr++;
    }

    printf("Letter frequency:\n");
    for (int i = 0; i < 26; i++) {
        if (frequency[i] > 0) {
            printf("'%c': %d\n", i + 'a', frequency[i]);
        }
    }
}

void reverseText(const char *text) {
    int len = strlen(text);
    char reversed[MAX_TEXT_LENGTH];

    for (int i = 0; i < len; i++) {
        reversed[i] = text[len - 1 - i];
    }
    reversed[len] = '\0'; // Null-terminate the reversed string

    printf("Reversed text:\n%s\n", reversed);
}