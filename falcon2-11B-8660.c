//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGE_LENGTH 512
#define MAX_EMAIL_LENGTH 64
#define MAX_HOSTNAME_LENGTH 64

void send_email(char *hostname, char *username, char *password, char *email, char *message) {
    char command[MAX_MESSAGE_LENGTH];
    strcpy(command, "EHLO");
    strcat(command, hostname);
    strcat(command, "\r\n");

    strcat(command, "MAIL FROM:");
    strcat(command, email);
    strcat(command, "\r\n");

    strcat(command, "RCPT TO:");
    strcat(command, email);
    strcat(command, "\r\n");

    strcat(command, "DATA\r\n");
    strcat(command, "From: ");
    strcat(command, username);
    strcat(command, "\r\n");
    strcat(command, "To: ");
    strcat(command, email);
    strcat(command, "\r\n");
    strcat(command, "Subject: ");
    strcat(command, "SMTP Client");
    strcat(command, "\r\n\r\n");
    strcat(command, message);
    strcat(command, ".\r\n");

    FILE *fp = popen(command, "w");
    if (fp!= NULL) {
        fprintf(fp, "Successfully sent email.\n");
        pclose(fp);
    } else {
        fprintf(stderr, "Failed to send email.\n");
    }
}

int main() {
    char hostname[MAX_HOSTNAME_LENGTH];
    char username[MAX_EMAIL_LENGTH];
    char password[MAX_EMAIL_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char message[MAX_MESSAGE_LENGTH];

    printf("Enter hostname: ");
    fgets(hostname, sizeof(hostname), stdin);
    hostname[strcspn(hostname, "\n")] = '\0';

    printf("Enter username: ");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = '\0';

    printf("Enter password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    printf("Enter email: ");
    fgets(email, sizeof(email), stdin);
    email[strcspn(email, "\n")] = '\0';

    printf("Enter message: ");
    fgets(message, sizeof(message), stdin);
    message[strcspn(message, "\n")] = '\0';

    send_email(hostname, username, password, email, message);

    return 0;
}