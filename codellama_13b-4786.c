//Code Llama-13B DATASET v1.0 Category: Spam Detection System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LENGTH 256

struct Message {
    char content[MAX_LENGTH];
    bool is_spam;
};

struct Message create_message(char* content) {
    struct Message message;
    strcpy(message.content, content);
    message.is_spam = false;
    return message;
}

void detect_spam(struct Message* message) {
    if (strstr(message->content, "URGENT") != NULL) {
        message->is_spam = true;
    }
    if (strstr(message->content, "PLEASE") != NULL) {
        message->is_spam = true;
    }
    if (strstr(message->content, "CLICK") != NULL) {
        message->is_spam = true;
    }
}

void print_message(struct Message* message) {
    if (message->is_spam) {
        printf("SPAM ALERT! DO NOT OPEN\n");
    } else {
        printf("%s\n", message->content);
    }
}

int main() {
    struct Message message1 = create_message("Hello, world!");
    detect_spam(&message1);
    print_message(&message1);

    struct Message message2 = create_message("URGENT: Open this link now!");
    detect_spam(&message2);
    print_message(&message2);

    struct Message message3 = create_message("PLEASE click this link.");
    detect_spam(&message3);
    print_message(&message3);

    return 0;
}