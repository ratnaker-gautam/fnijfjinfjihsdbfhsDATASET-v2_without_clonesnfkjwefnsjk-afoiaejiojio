//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256

// Structure to store message data
typedef struct {
    char message[MAX_LENGTH];
    int spam_score;
} Message;

// Function prototypes
void input_messages(Message messages[], int *count);
void evaluate_spam(Message messages[], int count);
void display_spam_results(const Message messages[], int count);
int calculate_spam_score(const char *message);

// Main function
int main() {
    Message messages[MAX_MESSAGES];
    int message_count = 0;

    // Input messages
    input_messages(messages, &message_count);

    // Evaluate if messages are spam
    evaluate_spam(messages, message_count);

    // Display results
    display_spam_results(messages, message_count);

    return 0;
}

// Function to input messages from the user
void input_messages(Message messages[], int *count) {
    printf("Enter up to %d messages (type 'exit' to finish):\n", MAX_MESSAGES);
    while (*count < MAX_MESSAGES) {
        printf("Message %d: ", *count + 1);
        fgets(messages[*count].message, MAX_LENGTH, stdin);
        
        // Remove newline character if present
        messages[*count].message[strcspn(messages[*count].message, "\n")] = 0;

        // Exit condition
        if (strcmp(messages[*count].message, "exit") == 0) {
            break;
        }

        (*count)++;
    }
}

// Function to evaluate spam score for each message
void evaluate_spam(Message messages[], int count) {
    for (int i = 0; i < count; i++) {
        messages[i].spam_score = calculate_spam_score(messages[i].message);
    }
}

// Function to calculate the spam score based on certain keywords and patterns
int calculate_spam_score(const char *message) {
    const char *spam_keywords[] = {
        "win", "free", "winner", "cash", "click", "subscribe", "urgent",
        "risk-free", "discount", "money", "prize", "buy now", "limited time",
        "act now", "guarantee", "bonus", NULL // NULL terminates the array
    };
    int score = 0;

    for (int i = 0; spam_keywords[i] != NULL; i++) {
        if (strstr(message, spam_keywords[i]) != NULL) {
            score++;
        }
    }

    // Simple additional rule for messages longer than 200 characters
    if (strlen(message) > 200) {
        score += 2; // Penalty for excessively long messages
    }

    return score;
}

// Function to display the spam results
void display_spam_results(const Message messages[], int count) {
    printf("\nSpam Evaluation Results:\n");
    for (int i = 0; i < count; i++) {
        printf("Message %d: \"%s\" - Spam Score: %d\n", i + 1, messages[i].message, messages[i].spam_score);
        
        if (messages[i].spam_score > 2) {
            printf("=> Status: SPAM DETECTED\n");
        } else {
            printf("=> Status: Not Spam\n");
        }
    }
}