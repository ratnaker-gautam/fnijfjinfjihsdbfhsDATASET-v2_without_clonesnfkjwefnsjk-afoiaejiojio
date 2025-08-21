//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: Donald Knuth
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define SMTP_SERVER "smtp.example.com"
#define FROM_EMAIL "from@example.com"
#define TO_EMAIL "to@example.com"
#define SUBJECT "Hello, World!"
#define MESSAGE "This is a test email sent from a C program."

bool send_email(char* from_email, char* to_email, char* subject, char* message, bool debug) {
    char smtp_buffer[1024];
    char to_buffer[256];
    char from_buffer[256];
    char subject_buffer[256];
    char message_buffer[4096];
    char auth_buffer[1024];
    char response_buffer[1024];

    snprintf(to_buffer, sizeof(to_buffer), "%s", to_email);
    snprintf(from_buffer, sizeof(from_buffer), "%s", from_email);
    snprintf(subject_buffer, sizeof(subject_buffer), "%s", subject);
    snprintf(message_buffer, sizeof(message_buffer), "%s", message);

    if (debug) {
        printf("Sending email to: %s\n", to_buffer);
        printf("From: %s\n", from_buffer);
        printf("Subject: %s\n", subject_buffer);
        printf("Message:\n%s\n", message_buffer);
    }

    snprintf(smtp_buffer, sizeof(smtp_buffer), "EHLO %s\r\n", SMTP_SERVER);
    if (debug) {
        printf("SMTP EHLO: %s\n", smtp_buffer);
    }

    if (strstr(response_buffer, "250 OK")) {
        snprintf(smtp_buffer, sizeof(smtp_buffer), "MAIL FROM: %s\r\n", from_buffer);
        if (debug) {
            printf("SMTP MAIL FROM: %s\n", smtp_buffer);
        }

        if (strstr(response_buffer, "250 OK")) {
            snprintf(smtp_buffer, sizeof(smtp_buffer), "RCPT TO: %s\r\n", to_buffer);
            if (debug) {
                printf("SMTP RCPT TO: %s\n", smtp_buffer);
            }

            if (strstr(response_buffer, "250 OK")) {
                snprintf(smtp_buffer, sizeof(smtp_buffer), "DATA\r\n");
                if (debug) {
                    printf("SMTP DATA: %s\n", smtp_buffer);
                }

                snprintf(smtp_buffer, sizeof(smtp_buffer), "From: %s\r\n", from_buffer);
                if (debug) {
                    printf("SMTP From: %s\n", smtp_buffer);
                }

                snprintf(smtp_buffer, sizeof(smtp_buffer), "To: %s\r\n", to_buffer);
                if (debug) {
                    printf("SMTP To: %s\n", smtp_buffer);
                }

                snprintf(smtp_buffer, sizeof(smtp_buffer), "Subject: %s\r\n", subject_buffer);
                if (debug) {
                    printf("SMTP Subject: %s\n", smtp_buffer);
                }

                snprintf(smtp_buffer, sizeof(smtp_buffer), "\r\n");
                if (debug) {
                    printf("SMTP\r\n");
                }

                snprintf(smtp_buffer, sizeof(smtp_buffer), "%s", message_buffer);
                if (debug) {
                    printf("SMTP Message: %s\n", smtp_buffer);
                }

                snprintf(smtp_buffer, sizeof(smtp_buffer), ".\r\n");
                if (debug) {
                    printf("SMTP.\n");
                }

                if (strstr(response_buffer, "250 OK")) {
                    snprintf(smtp_buffer, sizeof(smtp_buffer), "QUIT\r\n");
                    if (debug) {
                        printf("SMTP QUIT: %s\n", smtp_buffer);
                    }

                    if (strstr(response_buffer, "221")) {
                        printf("Email sent successfully!\n");
                        return true;
                    } else {
                        printf("Error sending email.\n");
                        return false;
                    }
                } else {
                    printf("Error sending email.\n");
                    return false;
                }
            } else {
                printf("Error sending email.\n");
                return false;
            }
        } else {
            printf("Error sending email.\n");
            return false;
        }
    } else {
        printf("Error sending email.\n");
        return false;
    }
}

int main() {
    bool debug = true;
    send_email(FROM_EMAIL, TO_EMAIL, SUBJECT, MESSAGE, debug);
    return 0;
}