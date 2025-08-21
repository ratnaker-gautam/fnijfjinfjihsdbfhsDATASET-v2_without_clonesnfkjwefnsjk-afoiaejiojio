//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: innovative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256

// Struct to hold message data
typedef struct {
    char content[MAX_LENGTH];
    int word_count;
    bool is_spam;
} Message;

// Function to split the message into individual words
int count_words(const char* message) {
    int count = 0;
    char* temp = strdup(message);
    char* token = strtok(temp, " ");

    while (token != NULL) {
        count++;
        token = strtok(NULL, " ");
    }
    free(temp);
    return count;
}

// Function to assess whether the message is spam based on simple rules
bool is_spam_message(const char* message) {
    const char* spam_keywords[] = {
        "money", "free", "win", "click", "buy", 
        "discount", "limited", "offer", "urgent", 
        "winner", "cash", "broke", "rich"
    };
    int spam_threshold = 3; // Threshold for considering as spam
    int keyword_count = 0;

    for (int i = 0; i < sizeof(spam_keywords) / sizeof(spam_keywords[0]); i++) {
        if (strstr(message, spam_keywords[i]) != NULL) {
            keyword_count++;
        }
        // Early exit if we already found enough spam indicators
        if (keyword_count >= spam_threshold) {
            return true;
        }
    }
    return false;
}

// Function to log the results
void log_message(const Message* msg) {
    FILE* log_file = fopen("spam_log.txt", "a");
    if (log_file != NULL) {
        fprintf(log_file, "Message: %s\nWord Count: %d\nSpam Status: %s\n\n",
                msg->content, msg->word_count, msg->is_spam ? "SPAM" : "NOT SPAM");
        fclose(log_file);
    } else {
        perror("Failed to open log file");
    }
}

int main() {
    Message messages[MAX_MESSAGES];
    int msg_count = 0;
    
    printf("Welcome to the C Spam Detection System!\n");
    printf("Please enter messages (type 'exit' to finish):\n");

    while (msg_count < MAX_MESSAGES) {
        printf("Message %d: ", msg_count + 1);
        fgets(messages[msg_count].content, MAX_LENGTH, stdin);
   
        // Remove newline character
        size_t len = strlen(messages[msg_count].content);
        if (len > 0 && messages[msg_count].content[len - 1] == '\n') {
            messages[msg_count].content[len - 1] = '\0';
        }

        // Exit condition
        if (strcmp(messages[msg_count].content, "exit") == 0) {
            break;
        }

        // Process message
        messages[msg_count].word_count = count_words(messages[msg_count].content);
        messages[msg_count].is_spam = is_spam_message(messages[msg_count].content);

        // Log the message
        log_message(&messages[msg_count]);

        msg_count++;
    }

    // Summary Output
    printf("\nSummary of Messages Processed:\n");
    for (int i = 0; i < msg_count; i++) {
        printf("Message %d: '%s'\nWord Count: %d\nSpam Status: %s\n",
                i + 1, messages[i].content, messages[i].word_count, messages[i].is_spam ? "SPAM" : "NOT SPAM");
    }

    printf("All messages have been logged successfully.\n");
    return 0;
}