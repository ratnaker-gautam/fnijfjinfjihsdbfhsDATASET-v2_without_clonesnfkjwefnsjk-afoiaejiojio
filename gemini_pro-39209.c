//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of an email address
#define MAX_EMAIL_LENGTH 255

// Define the maximum number of words in a dictionary
#define MAX_DICTIONARY_WORDS 10000

// Define the maximum number of spam words in an email
#define MAX_SPAM_WORDS 100

// Define the spam score threshold
#define SPAM_SCORE_THRESHOLD 0.5

// Create a dictionary of spam words
char *spam_words[] = {
    "free", "offer", "discount", "win", "prize", "cash", "money", "click", "here",
    "subscribe", "unsubscribe", "remove", "spam", "virus", "malware", "phishing",
    "scam", "fraud", "lottery", "gambling", "porn", "sex", "drugs", "violence",
    "hate", "racism", "discrimination", "extremism", "terrorism"
};

// Create a function to check if an email is spam
int is_spam(char *email) {
    // Initialize the spam score
    float spam_score = 0.0;

    // Get the words in the email
    char *words[MAX_EMAIL_LENGTH];
    int num_words = 0;
    char *word = strtok(email, " ");
    while (word != NULL) {
        words[num_words++] = word;
        word = strtok(NULL, " ");
    }

    // Count the number of spam words in the email
    int num_spam_words = 0;
    for (int i = 0; i < num_words; i++) {
        for (int j = 0; j < MAX_SPAM_WORDS; j++) {
            if (strcmp(words[i], spam_words[j]) == 0) {
                num_spam_words++;
                break;
            }
        }
    }

    // Calculate the spam score
    spam_score = (float) num_spam_words / num_words;

    // Return whether the email is spam
    return spam_score >= SPAM_SCORE_THRESHOLD;
}

// Create a function to test the spam detection system
void test_spam_detection_system() {
    // Create a list of emails
    char *emails[] = {
        "This is a normal email.",
        "This is a spam email. It contains the words 'free' and 'discount'.",
        "This is a phishing email. It contains the words 'phishing' and 'fraud'.",
        "This is a malware email. It contains the words 'malware' and 'virus'.",
        "This is a spam email. It contains the words 'free' and 'discount'."
    };

    // Test each email
    for (int i = 0; i < sizeof(emails) / sizeof(emails[0]); i++) {
        int is_spam_result = is_spam(emails[i]);
        printf("Email %d: %s\n", i + 1, is_spam_result ? "spam" : "not spam");
    }
}

// Main function
int main() {
    // Test the spam detection system
    test_spam_detection_system();

    return 0;
}