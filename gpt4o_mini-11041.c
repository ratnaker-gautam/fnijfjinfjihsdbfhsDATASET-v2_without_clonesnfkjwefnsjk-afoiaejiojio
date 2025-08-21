//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 1000
#define SPAM_THRESHOLD 5
#define BLOCKED_WORDS 5

const char *blocked_words[BLOCKED_WORDS] = {
    "free",
    "winner",
    "click",
    "buy now",
    "limited offer"
};

int is_spam(const char *message) {
    int spam_count = 0;
    char *token;
    char message_copy[MAX_LEN];

    strcpy(message_copy, message);
    
    // Tokenization process
    token = strtok(message_copy, " ");
    while (token != NULL) {
        for (int i = 0; i < BLOCKED_WORDS; i++) {
            // Convert token to lowercase for comparison
            char lower_token[MAX_LEN];
            for (int j = 0; token[j]; j++) {
                lower_token[j] = tolower(token[j]);
            }
            lower_token[strlen(token)] = '\0';

            if (strcmp(lower_token, blocked_words[i]) == 0) {
                spam_count++;
                break;
            }
        }
        token = strtok(NULL, " ");
    }

    return spam_count >= SPAM_THRESHOLD;
}

void log_spam(const char *message) {
    FILE *log_file = fopen("spam_log.txt", "a");
    if (log_file == NULL) {
        perror("Error opening log file");
        return;
    }
    fprintf(log_file, "Spam detected: %s\n", message);
    fclose(log_file);
}

void analyze_messages(FILE *input_file) {
    char message[MAX_LEN];

    while (fgets(message, sizeof(message), input_file)) {
        // Remove the newline character from the message
        message[strcspn(message, "\n")] = 0;

        if (is_spam(message)) {
            printf("Spam detected: %s\n", message);
            log_spam(message);
        } else {
            printf("Not a spam: %s\n", message);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        perror("Error opening input file");
        return EXIT_FAILURE;
    }

    analyze_messages(input_file);
    
    fclose(input_file);
    return EXIT_SUCCESS;
}