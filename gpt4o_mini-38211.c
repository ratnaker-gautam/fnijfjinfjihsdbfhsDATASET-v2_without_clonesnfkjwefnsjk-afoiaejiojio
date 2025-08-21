//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1024
#define SPAM_KEYWORDS 5

// Structure to hold spam keywords
typedef struct {
    char *keywords[SPAM_KEYWORDS];
} SpamDetector;

// Initialize the SpamDetector with common spam keywords
void initialize_spam_detector(SpamDetector *detector) {
    detector->keywords[0] = "free";
    detector->keywords[1] = "win";
    detector->keywords[2] = "cash";
    detector->keywords[3] = "click";
    detector->keywords[4] = "offer";
}

// Function to count the occurrence of spam keywords
int count_spam_words(const char *message, SpamDetector *detector) {
    int spam_count = 0;
    char *token;
    char temp_message[MAX_LENGTH];

    // Convert message to lowercase for case-insensitive comparison
    for(int i = 0; message[i]; i++) {
        temp_message[i] = tolower(message[i]);
    }
    temp_message[strlen(message)] = '\0';

    // Tokenize the message
    token = strtok(temp_message, " ,.!?;:\n\r");
    while (token != NULL) {
        for (int i = 0; i < SPAM_KEYWORDS; i++) {
            if (strcmp(token, detector->keywords[i]) == 0) {
                spam_count++;
                break; // No need to check more keywords
            }
        }
        token = strtok(NULL, " ,.!?;:\n\r");
    }
    return spam_count;
}

// Function to store message into a file
void store_message(const char *filename, const char *message) {
    FILE *file = fopen(filename, "a");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }
    fprintf(file, "%s\n", message);
    fclose(file);
}

// Function to analyze messages
void analyze_message(const char *message, SpamDetector *detector) {
    int spam_count = count_spam_words(message, detector);
    
    if (spam_count > 0) {
        printf("Message flagged as spam! Detected %d spam keyword(s).\n", spam_count);
    } else {
        printf("Message is clean.\n");
    }

    // Store the message regardless of spam status
    store_message("messages.txt", message);
}

int main() {
    SpamDetector detector;
    initialize_spam_detector(&detector);

    char input[MAX_LENGTH];

    printf("Welcome to the Spam Detection System!\n");
    printf("Enter a message (Type 'exit' to quit):\n");

    while (1) {
        // Capture user input
        printf("> ");
        fgets(input, MAX_LENGTH, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        // Exit condition
        if (strcmp(input, "exit") == 0) {
            break;
        }

        // Analyze the incoming message
        analyze_message(input, &detector);
    }

    printf("Exiting the Spam Detection System. Goodbye!\n");
    return 0;
}