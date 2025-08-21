//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LINES 100
#define MAX_NAME_LENGTH 25

typedef struct {
    char name[MAX_NAME_LENGTH];
    char message[MAX_LINES];
} romantic_message_t;

void init_messages(romantic_message_t *messages, int num_messages) {
    int i;
    for (i = 0; i < num_messages; i++) {
        messages[i].name[0] = '\0';
        messages[i].message[0] = '\0';
    }
}

void add_message(romantic_message_t *messages, char *name, char *message) {
    int i;
    for (i = 0; i < MAX_LINES; i++) {
        if (messages[i].name[0] == '\0') {
            strcpy(messages[i].name, name);
            strcpy(messages[i].message, message);
            break;
        }
    }
}

void print_messages(romantic_message_t *messages, int num_messages) {
    int i;
    for (i = 0; i < num_messages; i++) {
        printf("%s says: %s\n", messages[i].name, messages[i].message);
    }
}

int main() {
    romantic_message_t messages[MAX_LINES];
    int num_messages = 0;

    // Initialize messages
    init_messages(messages, MAX_LINES);

    // Add messages
    add_message(messages, "Catherine", "I love you more than pizza.");
    add_message(messages, "John", "You are the pepperoni to my sauce.");
    add_message(messages, "Emma", "I'm so lucky to have you in my life.");

    // Print messages
    print_messages(messages, num_messages);

    return 0;
}