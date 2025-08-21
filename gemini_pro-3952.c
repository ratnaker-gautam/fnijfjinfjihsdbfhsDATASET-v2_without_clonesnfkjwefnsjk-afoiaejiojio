//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Spam detection algorithm
int is_spam(char *message) {
    // Check for common spam keywords
    char *keywords[] = {"free", "$$$", "click here", "viagra", "make money"};
    for (int i = 0; i < 5; i++) {
        if (strstr(message, keywords[i])) {
            return 1;
        }
    }

    // Check for excessive punctuation
    int punctuation_count = 0;
    for (int i = 0; message[i]; i++) {
        if (strchr(".,;:?!", message[i])) {
            punctuation_count++;
        }
    }
    if (punctuation_count > 10) {
        return 1;
    }

    // Check for repetitive words
    char *words[100];
    int word_count = 0;
    char *token = strtok(message, " ");
    while (token) {
        words[word_count++] = token;
        token = strtok(NULL, " ");
    }
    for (int i = 0; i < word_count; i++) {
        for (int j = i + 1; j < word_count; j++) {
            if (strcmp(words[i], words[j]) == 0) {
                return 1;
            }
        }
    }

    // Return 0 if no spam indicators are found
    return 0;
}

int main() {
    // Get the user's input
    char message[1024];
    printf("Enter a message: ");
    fgets(message, 1024, stdin);

    // Check if the message is spam
    int result = is_spam(message);

    // Print the result
    if (result) {
        printf("The message is spam.\n");
    } else {
        printf("The message is not spam.\n");
    }

    return 0;
}