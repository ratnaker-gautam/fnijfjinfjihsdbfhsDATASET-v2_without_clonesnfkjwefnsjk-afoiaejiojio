//Falcon2-11B DATASET v1.0 Category: Spam Detection System ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EMAIL_LENGTH 100
#define MAX_MESSAGE_LENGTH 500

int main() {
    // Create a buffer to store the email message
    char message[MAX_MESSAGE_LENGTH];

    // Prompt the user to enter an email address
    printf("Enter an email address: ");
    fgets(message, sizeof(message), stdin);

    // Remove the newline character from the email address
    message[strcspn(message, "\n")] = '\0';

    // Convert the email address to lowercase for case-insensitive comparison
    for (int i = 0; i < strlen(message); i++) {
        message[i] = tolower(message[i]);
    }

    // Check if the email address is in the format of "name@domain"
    if (strstr(message, "@") == NULL) {
        printf("Invalid email address\n");
        return 1;
    }

    // Prompt the user to enter a message
    printf("Enter a message: ");
    fgets(message, sizeof(message), stdin);

    // Remove the newline character from the message
    message[strcspn(message, "\n")] = '\0';

    // Check if the message is longer than 500 characters
    if (strlen(message) > MAX_MESSAGE_LENGTH) {
        printf("Message is too long\n");
        return 1;
    }

    // Check if the message contains any spam keywords
    char keywords[][50] = {"buy now", "limited time offer", "free trial", "act now"};
    for (int i = 0; i < 4; i++) {
        if (strstr(message, keywords[i])!= NULL) {
            printf("Spam detected\n");
            return 1;
        }
    }

    // Check if the message contains any profanity
    char profanity[][50] = {"fuck", "shit", "ass", "bitch"};
    for (int i = 0; i < 4; i++) {
        if (strstr(message, profanity[i])!= NULL) {
            printf("Profanity detected\n");
            return 1;
        }
    }

    // If the message passes all the checks, it is considered spam-free
    printf("No spam detected\n");

    return 0;
}