//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define a struct to store the spam detection result
typedef struct spam_detection_result {
    int is_spam;
    float spam_score;
} spam_detection_result_t;

// Define the spam detection function
spam_detection_result_t spam_detection(char *text) {
    // Initialize the spam detection result
    spam_detection_result_t result = {0, 0.0};

    // Check the length of the text
    int length = strlen(text);
    if (length < 100) {
        // If the text is too short, it is likely not spam
        result.is_spam = 0;
        return result;
    }

    // Check for common spam words and phrases
    char *spam_words[] = {"free", "money", "click", "here", "win", "prize", "offer", "earn"};
    int num_spam_words = sizeof(spam_words) / sizeof(spam_words[0]);
    for (int i = 0; i < num_spam_words; i++) {
        if (strstr(text, spam_words[i]) != NULL) {
            // If any of the spam words are found, increment the spam score
            result.spam_score += 1.0;
        }
    }

    // Check for excessive punctuation
    int num_punctuation = 0;
    for (int i = 0; i < length; i++) {
        if (ispunct(text[i])) {
            // If a punctuation mark is found, increment the punctuation count
            num_punctuation++;
        }
    }
    if (num_punctuation > length / 10) {
        // If the punctuation count is excessive, increment the spam score
        result.spam_score += 1.0;
    }

    // Check for HTML tags
    if (strstr(text, "<") != NULL || strstr(text, ">") != NULL) {
        // If any HTML tags are found, increment the spam score
        result.spam_score += 1.0;
    }

    // Check for uppercase characters
    int num_uppercase = 0;
    for (int i = 0; i < length; i++) {
        if (isupper(text[i])) {
            // If an uppercase character is found, increment the uppercase count
            num_uppercase++;
        }
    }
    if (num_uppercase > length / 2) {
        // If the uppercase count is excessive, increment the spam score
        result.spam_score += 1.0;
    }

    // Check for suspicious links
    char *suspicious_links[] = {"http://", "https://", "www."};
    int num_suspicious_links = sizeof(suspicious_links) / sizeof(suspicious_links[0]);
    for (int i = 0; i < num_suspicious_links; i++) {
        if (strstr(text, suspicious_links[i]) != NULL) {
            // If any of the suspicious links are found, increment the spam score
            result.spam_score += 1.0;
        }
    }

    // Check for a high spam score
    if (result.spam_score > 3.0) {
        // If the spam score is high, set the is_spam flag to true
        result.is_spam = 1;
    }

    // Return the spam detection result
    return result;
}

// Define the main function
int main() {
    // Get the text to be checked for spam
    char text[] = "This is a test of the spam detection system. It is a long text with some common spam words and phrases, such as 'free', 'money', and 'click here'. It also has some excessive punctuation, HTML tags, and uppercase characters. Additionally, it contains some suspicious links. The spam detection system should be able to detect that this text is spam.";

    // Call the spam detection function
    spam_detection_result_t result = spam_detection(text);

    // Print the spam detection result
    if (result.is_spam) {
        printf("The text is spam.\n");
    } else {
        printf("The text is not spam.\n");
    }

    return 0;
}