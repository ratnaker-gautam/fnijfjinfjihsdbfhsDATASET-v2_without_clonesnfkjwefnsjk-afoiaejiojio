//Gemma-7B DATASET v1.0 Category: Email Client ; Style: shape shifting
#include <stdio.h>
#include <string.h>

#define MAX_MESSAGES 10

typedef struct Message {
    char sender[20];
    char recipient[20];
    char subject[20];
    char message[MAX_MESSAGES];
} Message;

int main() {

    Message messages[MAX_MESSAGES];

    // Initialize messages
    for (int i = 0; i < MAX_MESSAGES; i++) {
        messages[i].sender[0] = '\0';
        messages[i].recipient[0] = '\0';
        messages[i].subject[0] = '\0';
        messages[i].message[0] = '\0';
    }

    // Get the number of messages
    int num_messages = 0;

    // Loop over the messages
    while (messages[num_messages].sender[0] != '\0') {
        // Get the sender, recipient, subject, and message
        printf("Enter the sender: ");
        scanf("%s", messages[num_messages].sender);

        printf("Enter the recipient: ");
        scanf("%s", messages[num_messages].recipient);

        printf("Enter the subject: ");
        scanf("%s", messages[num_messages].subject);

        printf("Enter the message: ");
        scanf("%s", messages[num_messages].message);

        // Increment the number of messages
        num_messages++;
    }

    // Display the messages
    for (int i = 0; i < num_messages; i++) {
        printf("From: %s\n", messages[i].sender);
        printf("To: %s\n", messages[i].recipient);
        printf("Subject: %s\n", messages[i].subject);
        printf("Message: %s\n", messages[i].message);
        printf("\n");
    }

    return 0;
}