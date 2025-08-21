//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: Alan Turing
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_MESSAGES 1000
#define MAX_LENGTH 256
#define SPAM_WORDS 5

const char *spam_keywords[SPAM_WORDS] = {
    "win", 
    "free", 
    "urgent", 
    "money", 
    "click"
};

typedef struct {
    char message[MAX_LENGTH];
    int spam_score;
} Message;

Message messages[MAX_MESSAGES];
int message_count = 0;

// Function to calculate spam score based on keywords
int calculate_spam_score(const char *message) {
    int score = 0;
    for (int i = 0; i < SPAM_WORDS; i++) {
        if (strstr(message, spam_keywords[i]) != NULL) {
            score++;
        }
    }
    return score;
}

// Function to add a message to the array
void add_message(const char *msg) {
    if (message_count < MAX_MESSAGES) {
        strncpy(messages[message_count].message, msg, MAX_LENGTH);
        messages[message_count].spam_score = calculate_spam_score(msg);
        message_count++;
    } else {
        printf("Message limit reached!\n");
    }
}

// Function to display messages and their spam score
void display_messages() {
    printf("Message List:\n");
    for (int i = 0; i < message_count; i++) {
        printf("Message %d: %s\n", i + 1, messages[i].message);
        printf("Spam Score: %d\n", messages[i].spam_score);
        if (messages[i].spam_score > 0) {
            printf("Classification: SPAM\n\n");
        } else {
            printf("Classification: NOT SPAM\n\n");
        }
    }
}

// Function to sort messages by spam score
void sort_messages_by_spam_score() {
    for (int i = 0; i < message_count - 1; i++) {
        for (int j = i + 1; j < message_count; j++) {
            if (messages[i].spam_score < messages[j].spam_score) {
                Message temp = messages[i];
                messages[i] = messages[j];
                messages[j] = temp;
            }
        }
    }
}

// Function to read messages from a file
void read_messages_from_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        // Remove trailing newline character
        line[strcspn(line, "\n")] = '\0';
        add_message(line);
    }

    fclose(file);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    read_messages_from_file(argv[1]);
    sort_messages_by_spam_score();
    display_messages();

    return EXIT_SUCCESS;
}