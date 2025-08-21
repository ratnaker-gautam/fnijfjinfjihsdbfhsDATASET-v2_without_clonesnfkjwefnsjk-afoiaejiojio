//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a spam message
#define MAX_MESSAGE_LENGTH 1024

// Define the probability threshold for classifying a message as spam
#define SPAM_PROBABILITY_THRESHOLD 0.5

// Define the number of features used in the spam detection model
#define NUM_FEATURES 10

// Define the feature names
const char *feature_names[] = {
    "word_count",
    "avg_word_length",
    "num_capital_letters",
    "num_exclamation_marks",
    "num_question_marks",
    "num_urls",
    "num_email_addresses",
    "num_phone_numbers",
    "num_spam_trigger_words",
    "num_stop_words"
};

// Define the feature weights
const double feature_weights[] = {
    0.2,
    0.1,
    0.1,
    0.1,
    0.1,
    0.1,
    0.1,
    0.1,
    0.1,
    0.1
};

// Define the spam trigger words
const char *spam_trigger_words[] = {
    "free",
    "win",
    "click",
    "buy",
    "now",
    "urgent",
    "limited",
    "exclusive",
    "guarantee"
};

// Define the stop words
const char *stop_words[] = {
    "a",
    "an",
    "the",
    "is",
    "are",
    "was",
    "were",
    "be",
    "been",
    "being"
};

// Calculate the word count of a message
int word_count(const char *message) {
    int count = 0;
    char *token = strtok(message, " ");
    while (token != NULL) {
        count++;
        token = strtok(NULL, " ");
    }
    return count;
}

// Calculate the average word length of a message
double avg_word_length(const char *message) {
    int word_count = 0;
    int total_length = 0;
    char *token = strtok(message, " ");
    while (token != NULL) {
        word_count++;
        total_length += strlen(token);
        token = strtok(NULL, " ");
    }
    return (double)total_length / word_count;
}

// Calculate the number of capital letters in a message
int num_capital_letters(const char *message) {
    int count = 0;
    for (int i = 0; i < strlen(message); i++) {
        if (message[i] >= 'A' && message[i] <= 'Z') {
            count++;
        }
    }
    return count;
}

// Calculate the number of exclamation marks in a message
int num_exclamation_marks(const char *message) {
    int count = 0;
    for (int i = 0; i < strlen(message); i++) {
        if (message[i] == '!') {
            count++;
        }
    }
    return count;
}

// Calculate the number of question marks in a message
int num_question_marks(const char *message) {
    int count = 0;
    for (int i = 0; i < strlen(message); i++) {
        if (message[i] == '?') {
            count++;
        }
    }
    return count;
}

// Calculate the number of URLs in a message
int num_urls(const char *message) {
    int count = 0;
    char *token = strtok(message, " ");
    while (token != NULL) {
        if (strstr(token, "http") != NULL || strstr(token, "www") != NULL) {
            count++;
        }
        token = strtok(NULL, " ");
    }
    return count;
}

// Calculate the number of email addresses in a message
int num_email_addresses(const char *message) {
    int count = 0;
    char *token = strtok(message, " ");
    while (token != NULL) {
        if (strstr(token, "@") != NULL) {
            count++;
        }
        token = strtok(NULL, " ");
    }
    return count;
}

// Calculate the number of phone numbers in a message
int num_phone_numbers(const char *message) {
    int count = 0;
    char *token = strtok(message, " ");
    while (token != NULL) {
        if (strstr(token, "-") != NULL && strlen(token) == 10) {
            count++;
        }
        token = strtok(NULL, " ");
    }
    return count;
}

// Calculate the number of spam trigger words in a message
int num_spam_trigger_words(const char *message) {
    int count = 0;
    char *token = strtok(message, " ");
    while (token != NULL) {
        for (int i = 0; i < sizeof(spam_trigger_words) / sizeof(spam_trigger_words[0]); i++) {
            if (strcmp(token, spam_trigger_words[i]) == 0) {
                count++;
            }
        }
        token = strtok(NULL, " ");
    }
    return count;
}

// Calculate the number of stop words in a message
int num_stop_words(const char *message) {
    int count = 0;
    char *token = strtok(message, " ");
    while (token != NULL) {
        for (int i = 0; i < sizeof(stop_words) / sizeof(stop_words[0]); i++) {
            if (strcmp(token, stop_words[i]) == 0) {
                count++;
            }
        }
        token = strtok(NULL, " ");
    }
    return count;
}

// Calculate the probability of a message being spam
double spam_probability(const char *message) {
    double probability = 0.0;
    double features[NUM_FEATURES];
    features[0] = word_count(message);
    features[1] = avg_word_length(message);
    features[2] = num_capital_letters(message);
    features[3] = num_exclamation_marks(message);
    features[4] = num_question_marks(message);
    features[5] = num_urls(message);
    features[6] = num_email_addresses(message);
    features[7] = num_phone_numbers(message);
    features[8] = num_spam_trigger_words(message);
    features[9] = num_stop_words(message);
    for (int i = 0; i < NUM_FEATURES; i++) {
        probability += features[i] * feature_weights[i];
    }
    return probability;
}

// Classify a message as spam or not spam
int classify_spam(const char *message) {
    double probability = spam_probability(message);
    if (probability >= SPAM_PROBABILITY_THRESHOLD) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    // Get the message from the user
    char message[MAX_MESSAGE_LENGTH];
    printf("Enter the message: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    // Classify the message as spam or not spam
    int is_spam = classify_spam(message);

    // Print the result
    if (is_spam) {
        printf("The message is spam.\n");
    } else {
        printf("The message is not spam.\n");
    }

    return 0;
}