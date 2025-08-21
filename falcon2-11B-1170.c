//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: complex
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

void sendEmail(const char* from, const char* to, const char* subject, const char* message) {
    // Connect to the SMTP server
    FILE* connection = fopen("smtp.example.com:25", "w");
    if (connection == NULL) {
        fprintf(stderr, "Error connecting to SMTP server\n");
        return;
    }

    // Send the HELO command
    if (fputs("HELO example.com\r\n", connection) == EOF) {
        fprintf(stderr, "Error sending HELO command\n");
        fclose(connection);
        return;
    }

    // Send the EHLO command if the server supports it
    if (fputs("EHLO example.com\r\n", connection) == EOF) {
        fprintf(stderr, "Error sending EHLO command\n");
        fclose(connection);
        return;
    }

    // Send the MAIL FROM command
    if (fputs("MAIL FROM: <from@example.com>\r\n", connection) == EOF) {
        fprintf(stderr, "Error sending MAIL FROM command\n");
        fclose(connection);
        return;
    }

    // Send the RCPT TO command for each recipient
    char recipients[100];
    for (int i = 0; i < strlen(to); i++) {
        if (fputs("RCPT TO: <", connection) == EOF) {
            fprintf(stderr, "Error sending RCPT TO command\n");
            fclose(connection);
            return;
        }
        strcat(recipients, "<to@example.com>");
        if (i < strlen(to) - 1) {
            strcat(recipients, ",");
        }
        if (fputs(recipients, connection) == EOF) {
            fprintf(stderr, "Error sending RCPT TO command\n");
            fclose(connection);
            return;
        }
    }

    // Send the DATA command
    if (fputs("DATA\r\n", connection) == EOF) {
        fprintf(stderr, "Error sending DATA command\n");
        fclose(connection);
        return;
    }

    // Send the subject line
    if (fputs("Subject: ", connection) == EOF) {
        fprintf(stderr, "Error sending subject line\n");
        fclose(connection);
        return;
    }
    if (fputs(subject, connection) == EOF) {
        fprintf(stderr, "Error sending subject line\n");
        fclose(connection);
        return;
    }

    // Send the message body
    if (fputs("From: ", connection) == EOF) {
        fprintf(stderr, "Error sending From line\n");
        fclose(connection);
        return;
    }
    if (fputs(from, connection) == EOF) {
        fprintf(stderr, "Error sending From line\n");
        fclose(connection);
        return;
    }
    if (fputs("\r\n", connection) == EOF) {
        fprintf(stderr, "Error sending newline\n");
        fclose(connection);
        return;
    }
    if (fputs(message, connection) == EOF) {
        fprintf(stderr, "Error sending message\n");
        fclose(connection);
        return;
    }

    // Send the QUIT command
    if (fputs("QUIT\r\n", connection) == EOF) {
        fprintf(stderr, "Error sending QUIT command\n");
        fclose(connection);
        return;
    }

    // Close the connection
    fclose(connection);
}

int main() {
    const char* from = "sender@example.com";
    const char* to = "recipient@example.com";
    const char* subject = "SMTP Client Example";
    const char* message = "This is an example message sent by a SMTP client.";
    sendEmail(from, to, subject, message);
    return 0;
}