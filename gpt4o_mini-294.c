//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256
#define SPAM_THRESHOLD 3

// List of spam keywords
const char *spam_keywords[] = {
    "offer",
    "free",
    "winner",
    "cash",
    "gift",
    "click",
    "buy",
    "urgent",
    "limited",
    "prize",
    NULL
};

// Function to convert a string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to count spam keywords in a message
int count_spam_keywords(const char *message) {
    int count = 0;
    char msg_copy[MAX_LENGTH];

    strncpy(msg_copy, message, MAX_LENGTH);
    to_lowercase(msg_copy);

    for (const char **keyword = spam_keywords; *keyword != NULL; keyword++) {
        if (strstr(msg_copy, *keyword) != NULL) {
            count++;
        }
    }
    return count;
}

// Function to read messages from a file
void read_messages(const char *filename, char messages[MAX_MESSAGES][MAX_LENGTH], int *count) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file");
        exit(EXIT_FAILURE);
    }

    *count = 0;
    while (*count < MAX_MESSAGES && fgets(messages[*count], MAX_LENGTH, file)) {
        // Remove newline character
        messages[*count][strcspn(messages[*count], "\n")] = 0;
        (*count)++;
    }
    fclose(file);
}

// Function to analyze the messages and detect spam
void analyze_messages(char messages[MAX_MESSAGES][MAX_LENGTH], int count) {
    printf("Analyzing %d messages for spam...\n", count);
    for (int i = 0; i < count; i++) {
        int spam_count = count_spam_keywords(messages[i]);
        if (spam_count >= SPAM_THRESHOLD) {
            printf("Message %d: SPAM detected! (%d spam keywords found)\n", i + 1, spam_count);
        } else {
            printf("Message %d: Not spam (%d spam keywords found)\n", i + 1, spam_count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <messages_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char messages[MAX_MESSAGES][MAX_LENGTH];
    int message_count;

    read_messages(argv[1], messages, &message_count);
    analyze_messages(messages, message_count);
    
    return EXIT_SUCCESS;
}