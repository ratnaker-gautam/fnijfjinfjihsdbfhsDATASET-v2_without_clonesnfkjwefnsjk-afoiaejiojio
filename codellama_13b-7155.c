//Code Llama-13B DATASET v1.0 Category: Spam Detection System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 1024
#define SPAM_THRESHOLD 0.8

int is_spam(const char *line) {
    int spam_words = 0;
    int total_words = 0;
    char *word;

    // Split the line into words
    word = strtok(line, " ");
    while (word != NULL) {
        // Check if the word is a spam word
        if (strcmp(word, "viagra") == 0 || strcmp(word, "cialis") == 0 || strcmp(word, "porn") == 0) {
            spam_words++;
        }

        // Increment the total number of words
        total_words++;

        // Get the next word
        word = strtok(NULL, " ");
    }

    // Check if the spam words are more than the threshold
    if ((double)spam_words / total_words >= SPAM_THRESHOLD) {
        return 1;
    } else {
        return 0;
    }
}

int main(int argc, char *argv[]) {
    char line[MAX_LINE_LEN];
    int spam;

    // Read the input from the user
    while (fgets(line, MAX_LINE_LEN, stdin) != NULL) {
        // Check if the line is a spam
        spam = is_spam(line);

        // Print the result
        if (spam) {
            printf("SPAM\n");
        } else {
            printf("HAM\n");
        }
    }

    return 0;
}