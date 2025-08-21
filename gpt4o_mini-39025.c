//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256
#define MAX_MESSAGES 10

typedef struct {
    char messages[MAX_MESSAGES][MAX_LENGTH];
    int count;
} MessageStore;

// Function to add a message to the store
void add_message(MessageStore *store, const char *msg) {
    if (store->count < MAX_MESSAGES) {
        strncpy(store->messages[store->count], msg, MAX_LENGTH - 1);
        store->messages[store->count][MAX_LENGTH - 1] = '\0'; // Ensure null-termination
        store->count++;
    } else {
        printf("Storage full. Unable to add new message.\n");
    }
}

// Function to encode a message with a simple Caesar cipher
void encode_message(const char *src, char *dst, int shift) {
    while (*src) {
        if (*src >= 'a' && *src <= 'z') {
            *dst = (*src - 'a' + shift) % 26 + 'a';
        } else if (*src >= 'A' && *src <= 'Z') {
            *dst = (*src - 'A' + shift) % 26 + 'A';
        } else {
            *dst = *src; // Non-alphabetic characters should remain unchanged
        }
        src++;
        dst++;
    }
    *dst = '\0'; // Ensure the string is null-terminated
}

// Function to decode a message
void decode_message(const char *src, char *dst, int shift) {
    encode_message(src, dst, 26 - shift); // Reuse encode function for decoding
}

// Function to display messages in their encoded form
void display_messages(const MessageStore *store, int shift) {
    printf("Encoded Messages:\n");
    for (int i = 0; i < store->count; i++) {
        char encoded[MAX_LENGTH];
        encode_message(store->messages[i], encoded, shift);
        printf("Message %d: %s\n", i + 1, encoded);
    }
}

// Function to search and retrieve a message
void search_message(const MessageStore *store, const char *query) {
    printf("Searching for messages containing: '%s'\n", query);
    int found = 0;
    for (int i = 0; i < store->count; i++) {
        if (strstr(store->messages[i], query)) {
            printf("Found Message %d: %s\n", i + 1, store->messages[i]);
            found = 1;
        }
    }
    if (!found) {
        printf("No messages found containing '%s'.\n", query);
    }
}

int main() {
    MessageStore store;
    store.count = 0;
    
    // Sample messages to the apocalypse
    add_message(&store, "The last survivor has fallen.");
    add_message(&store, "Meet at the old oak tree.");
    add_message(&store, "Supplies are running low.");
    add_message(&store, "Stay away from the scorched streets.");
    add_message(&store, "The rain has returned, but not for long.");
    
    int shift = 3; // Define the shift for the Caesar cipher

    // Display encoded messages
    display_messages(&store, shift);
    
    // Searching for a specific message
    char query[MAX_LENGTH];
    printf("Enter a word or phrase to search for: ");
    fgets(query, MAX_LENGTH, stdin);
    query[strcspn(query, "\n")] = 0; // Remove trailing newline
    search_message(&store, query);

    return 0;
}