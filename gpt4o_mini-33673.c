//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256
#define KEYWORD_COUNT 5

typedef struct MessageNode {
    char message[MAX_LENGTH];
    struct MessageNode* next;
} MessageNode;

typedef struct Keyword {
    char word[MAX_LENGTH];
    int count;
} Keyword;

Keyword keywords[KEYWORD_COUNT] = {
    {"winner", 0},
    {"free", 0},
    {"click", 0},
    {"buy now", 0},
    {"limited time", 0}
};

MessageNode* messageListHead = NULL;

void add_message(const char* message) {
    MessageNode* newNode = (MessageNode*)malloc(sizeof(MessageNode));
    if (newNode) {
        strncpy(newNode->message, message, MAX_LENGTH);
        newNode->next = messageListHead;
        messageListHead = newNode;
    } else {
        printf("Memory allocation failed!\n");
    }
}

void count_keywords(const char* message) {
    for (int i = 0; i < KEYWORD_COUNT; i++) {
        if (strstr(message, keywords[i].word) != NULL) {
            keywords[i].count++;
        }
    }
}

void process_messages() {
    MessageNode* current = messageListHead;
    while (current != NULL) {
        count_keywords(current->message);
        current = current->next;
    }
}

void print_results() {
    printf("Spam Keyword Detection Results:\n");
    for (int i = 0; i < KEYWORD_COUNT; i++) {
        printf("  %s: %d occurrences\n", keywords[i].word, keywords[i].count);
    }
}

void free_messages() {
    MessageNode* current = messageListHead;
    MessageNode* nextNode;
    while (current != NULL) {
        nextNode = current->next;
        free(current);
        current = nextNode;
    }
    messageListHead = NULL;
}

int main() {
    char input[MAX_LENGTH];
    int messageCount = 0;

    printf("Enter messages to analyze (type 'exit' to stop):\n");

    while (messageCount < MAX_MESSAGES) {
        printf("Message %d: ", messageCount + 1);
        fgets(input, MAX_LENGTH, stdin);
        // Remove newline character from the end
        input[strcspn(input, "\n")] = '\0';
        
        if (strcmp(input, "exit") == 0) {
            break;
        }

        add_message(input);
        messageCount++;
    }

    process_messages();
    print_results();
    free_messages();

    return 0;
}