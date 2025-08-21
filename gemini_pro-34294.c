//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_EMAIL_SIZE 256
#define MAX_WORDS 256
#define MAX_STOP_WORDS 50
#define STOP_WORD_FILE "stop_words.txt"

// Global variables
char *stop_words[MAX_STOP_WORDS];
int num_stop_words;
char *common_spam_words[] = {"free", "offer", "win", "now", "guarantee"};
int num_common_spam_words = sizeof(common_spam_words) / sizeof(char *);
char *known_spam_emails[] = {"spam@example.com", "scam@example.com"};
int num_known_spam_emails = sizeof(known_spam_emails) / sizeof(char *);

// Function to load stop words from file
void load_stop_words() {
    FILE *fp;
    char line[MAX_EMAIL_SIZE];

    fp = fopen(STOP_WORD_FILE, "r");
    if (fp == NULL) {
        perror("Error opening stop words file");
        exit(1);
    }

    while (fgets(line, MAX_EMAIL_SIZE, fp) != NULL) {
        stop_words[num_stop_words++] = strdup(line);
    }

    fclose(fp);
}

// Function to check if a word is a stop word
int is_stop_word(char *word) {
    for (int i = 0; i < num_stop_words; i++) {
        if (strcmp(word, stop_words[i]) == 0) {
            return 1;
        }
    }

    return 0;
}

// Function to check if an email address is known to be spam
int is_known_spam_email(char *email) {
    for (int i = 0; i < num_known_spam_emails; i++) {
        if (strcmp(email, known_spam_emails[i]) == 0) {
            return 1;
        }
    }

    return 0;
}

// Function to calculate the spam score of an email
int calculate_spam_score(const char *text) {
    int score = 0;
    char *word;

    // Tokenize the text and count the number of occurrences of common spam words
    word = strtok(text, " ");
    while (word != NULL) {
        word = tolower(word);
        if (!is_stop_word(word)) {
            for (int i = 0; i < num_common_spam_words; i++) {
                if (strcmp(word, common_spam_words[i]) == 0) {
                    score++;
                }
            }
        }
        word = strtok(NULL, " ");
    }

    return score;
}

// Function to classify an email as spam or not
int classify_spam(const char *email, const char *text) {
    // Check if the email is known to be spam
    if (is_known_spam_email(email)) {
        return 1;
    }

    // Calculate the spam score of the email
    int score = calculate_spam_score(text);

    // Return 1 if the score is greater than or equal to the threshold, otherwise return 0
    return score >= 3;
}

// Main function
int main() {
    // Initialize global variables
    load_stop_words();

    // Get the email address and text from the user
    char email[MAX_EMAIL_SIZE];
    char text[2048];

    printf("Enter the email address: ");
    scanf("%s", email);

    printf("Enter the email text: ");
    scanf("\n%[^\n]%*c", text);

    // Classify the email as spam or not
    int is_spam = classify_spam(email, text);

    // Print the result
    if (is_spam) {
        printf("The email is classified as spam.\n");
    } else {
        printf("The email is classified as not spam.\n");
    }

    return 0;
}