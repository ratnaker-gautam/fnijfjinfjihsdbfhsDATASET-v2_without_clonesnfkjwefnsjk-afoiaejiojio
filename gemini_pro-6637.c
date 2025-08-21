//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of an email address.
#define MAX_EMAIL_LENGTH 256

// Define the maximum length of an email subject.
#define MAX_SUBJECT_LENGTH 256

// Define the maximum length of an email body.
#define MAX_BODY_LENGTH 1024

// Define the maximum number of recipients.
#define MAX_RECIPIENTS 10

// Define the structure of an email message.
typedef struct {
    char from[MAX_EMAIL_LENGTH];
    char to[MAX_RECIPIENTS][MAX_EMAIL_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
} email_message;

// Define the function to send an email message.
int send_email(email_message *message) {
    // Open a connection to the SMTP server.
    FILE *smtp = fopen("smtp.example.com", "w");
    if (smtp == NULL) {
        return -1;
    }

    // Send the HELO command.
    fprintf(smtp, "HELO smtp.example.com\r\n");

    // Send the MAIL FROM command.
    fprintf(smtp, "MAIL FROM: %s\r\n", message->from);

    // Send the RCPT TO commands.
    for (int i = 0; i < MAX_RECIPIENTS; i++) {
        if (strlen(message->to[i]) > 0) {
            fprintf(smtp, "RCPT TO: %s\r\n", message->to[i]);
        }
    }

    // Send the DATA command.
    fprintf(smtp, "DATA\r\n");

    // Send the email message.
    fprintf(smtp, "Subject: %s\r\n", message->subject);
    fprintf(smtp, "\r\n");
    fprintf(smtp, "%s\r\n", message->body);

    // Send the QUIT command.
    fprintf(smtp, "QUIT\r\n");

    // Close the connection to the SMTP server.
    fclose(smtp);

    return 0;
}

// Define the main function.
int main() {
    // Create a new email message.
    email_message message;

    // Set the sender's email address.
    strcpy(message.from, "sender@example.com");

    // Set the recipient's email address.
    strcpy(message.to[0], "recipient@example.com");

    // Set the email subject.
    strcpy(message.subject, "Hello, world!");

    // Set the email body.
    strcpy(message.body, "This is a test email message.");

    // Send the email message.
    send_email(&message);

    return 0;
}