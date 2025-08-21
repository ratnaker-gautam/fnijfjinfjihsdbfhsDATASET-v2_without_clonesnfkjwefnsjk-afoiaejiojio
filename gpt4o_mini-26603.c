//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 500
#define MAX_SENDER_LENGTH 50

typedef struct {
    char sender[MAX_SENDER_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
} Email;

typedef struct {
    Email inbox[MAX_EMAILS];
    int count;
} EmailClient;

// Function to create a new email
Email createEmail(const char *sender, const char *subject, const char *body) {
    Email newEmail;
    strncpy(newEmail.sender, sender, MAX_SENDER_LENGTH - 1);
    strncpy(newEmail.subject, subject, MAX_SUBJECT_LENGTH - 1);
    strncpy(newEmail.body, body, MAX_BODY_LENGTH - 1);
    return newEmail;
}

// Function to send an email
void sendEmail(EmailClient *client, const Email *email) {
    if (client->count < MAX_EMAILS) {
        client->inbox[client->count++] = *email;
        printf("Email sent:\nFrom: %s\nSubject: %s\nBody: %s\n\n",
               email->sender, email->subject, email->body);
    } else {
        printf("Inbox is full! Can't send more emails.\n");
    }
}

// Function to display all emails in the inbox
void displayInbox(const EmailClient *client) {
    printf("Your Inbox:\n");
    for (int i = 0; i < client->count; i++) {
        printf("Email %d\n", i + 1);
        printf("From: %s\n", client->inbox[i].sender);
        printf("Subject: %s\n", client->inbox[i].subject);
        printf("Body: %s\n\n", client->inbox[i].body);
    }
}

// Function to create a romantic message
void createRomanticMessage(Email *email, const char *loverName) {
    snprintf(email->subject, MAX_SUBJECT_LENGTH, "To My Dearest %s", loverName);
    snprintf(email->body, MAX_BODY_LENGTH,
        "My Beloved %s,\n\n"
        "In the garden of my heart, you are the most beautiful flower. "
        "Each day that I wake, thoughts of you dance like butterflies in the sun. "
        "Life is but an endless poem written by the stars, and you are the spark of inspiration, "
        "they sing of you.\n\n"
        "With every heartbeat, I cherish you more deeply.\n\n"
        "Forever yours,\n"
        "Your Loving Poet\n", loverName);
}

// The main function where love blossoms into a beautiful email client
int main() {
    EmailClient client = {{0}, 0};
    char loverName[MAX_SENDER_LENGTH];

    printf("Welcome to the Romantic Email Client!\n");
    printf("Please enter the name of your beloved: ");
    fgets(loverName, MAX_SENDER_LENGTH, stdin);
    loverName[strcspn(loverName, "\n")] = 0; // Remove newline

    Email romanticEmail = createEmail("Your Loving Poet", "", "");
    createRomanticMessage(&romanticEmail, loverName);

    sendEmail(&client, &romanticEmail);
    displayInbox(&client);

    // Simulating more romantic messages
    for (int i = 0; i < 3; i++) {
        printf("\nSending another romantic message...\n");
        Email anotherRomanticEmail = createEmail("Your Loving Poet", "", "");
        createRomanticMessage(&anotherRomanticEmail, loverName);
        sendEmail(&client, &anotherRomanticEmail);
    }

    printf("\nYour final inbox holds these sweet messages:\n");
    displayInbox(&client);

    printf("~ End of Romance ~\n");
    return 0;
}