//Code Llama-13B DATASET v1.0 Category: Spam Detection System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAIL_LENGTH 1024
#define MAX_WORD_LENGTH 32
#define MAX_WORDS 1024

struct email {
    char sender[MAX_EMAIL_LENGTH];
    char recipient[MAX_EMAIL_LENGTH];
    char subject[MAX_EMAIL_LENGTH];
    char body[MAX_EMAIL_LENGTH];
};

struct word_stats {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    struct email email;
    struct word_stats word_stats[MAX_WORDS];
    int word_count = 0;
    int i, j;

    // Initialize the email struct
    memset(&email, 0, sizeof(email));

    // Read the email from the console
    printf("Enter the email sender: ");
    fgets(email.sender, MAX_EMAIL_LENGTH, stdin);
    printf("Enter the email recipient: ");
    fgets(email.recipient, MAX_EMAIL_LENGTH, stdin);
    printf("Enter the email subject: ");
    fgets(email.subject, MAX_EMAIL_LENGTH, stdin);
    printf("Enter the email body: ");
    fgets(email.body, MAX_EMAIL_LENGTH, stdin);

    // Tokenize the email body
    char *token = strtok(email.body, " \n\t");
    while (token != NULL) {
        // Check if the word is already in the word_stats array
        for (i = 0; i < word_count; i++) {
            if (strcmp(token, word_stats[i].word) == 0) {
                // Word is already in the array, increment the count
                word_stats[i].count++;
                break;
            }
        }

        // If the word is not in the array, add it
        if (i == word_count) {
            strcpy(word_stats[word_count].word, token);
            word_stats[word_count].count = 1;
            word_count++;
        }

        // Get the next word
        token = strtok(NULL, " \n\t");
    }

    // Print the word stats
    printf("Word Statistics:\n");
    for (i = 0; i < word_count; i++) {
        printf("%s: %d\n", word_stats[i].word, word_stats[i].count);
    }

    return 0;
}