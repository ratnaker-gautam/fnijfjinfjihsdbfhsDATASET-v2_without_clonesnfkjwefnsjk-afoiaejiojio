//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256
#define SPAM_KEYWORDS 5

const char *spam_keywords[SPAM_KEYWORDS] = {
    "win", "free", "money", "click", "buy"
};

typedef struct {
    char message[MAX_LENGTH];
    int is_spam; 
} Message;

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int check_spam(const char *message) {
    for (int i = 0; i < SPAM_KEYWORDS; i++) {
        if (strstr(message, spam_keywords[i]) != NULL) {
            return 1;
        }
    }
    return 0;
}

void collect_messages(Message *messages, int *count) {
    char buffer[MAX_LENGTH];
    printf("Enter text messages (type 'exit' to finish):\n");
    while (*count < MAX_MESSAGES) {
        printf("Message %d: ", *count + 1);
        fgets(buffer, MAX_LENGTH, stdin);
        buffer[strcspn(buffer, "\n")] = 0;  // Remove newline character
        
        if (strcmp(buffer, "exit") == 0) {
            break;
        }
        
        strcpy(messages[*count].message, buffer);
        messages[*count].is_spam = check_spam(buffer);
        (*count)++;
    }
}

void display_results(Message *messages, int count) {
    printf("\nMessage Analysis Results:\n");
    for (int i = 0; i < count; i++) {
        printf("Message %d: \"%s\" - Status: %s\n", 
               i + 1, messages[i].message, messages[i].is_spam ? "SPAM" : "SAFE");
    }
}

int main() {
    Message messages[MAX_MESSAGES];
    int message_count = 0;

    collect_messages(messages, &message_count);
    display_results(messages, message_count);

    return 0;
}