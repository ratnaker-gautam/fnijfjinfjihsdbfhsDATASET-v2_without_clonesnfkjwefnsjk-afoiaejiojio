//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <errno.h>

#define PORT 25
#define MAX_LINE 1024
#define EMAIL_SERVER "smtp.gmail.com"
#define EMAIL_FROM "your_email@gmail.com"
#define EMAIL_TO "recipient_email@gmail.com"
#define EMAIL_SUBJECT "Subject"
#define EMAIL_BODY "Body"
#define EMAIL_DELIMITER "\r\n"

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[MAX_LINE];
    char *email_body = (char *) malloc(MAX_LINE * sizeof(char));

    if (email_body == NULL) {
        printf("Error: Memory allocation failed\n");
        exit(1);
    }

    strcpy(email_body, "From: ");
    strcat(email_body, EMAIL_FROM);
    strcat(email_body, EMAIL_DELIMITER);
    strcat(email_body, "To: ");
    strcat(email_body, EMAIL_TO);
    strcat(email_body, EMAIL_DELIMITER);
    strcat(email_body, "Subject: ");
    strcat(email_body, EMAIL_SUBJECT);
    strcat(email_body, EMAIL_DELIMITER);
    strcat(email_body, EMAIL_BODY);
    strcat(email_body, EMAIL_DELIMITER);
    strcat(email_body, EMAIL_DELIMITER);

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error: Socket creation failed\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(EMAIL_SERVER);

    if (connect(sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        printf("Error: Connection failed\n");
        exit(1);
    }

    printf("Connected to SMTP server\n");

    if (send(sock, email_body, strlen(email_body), 0) == -1) {
        printf("Error: Email body sending failed\n");
        exit(1);
    }

    printf("Email body sent successfully\n");

    close(sock);
    printf("Connection closed\n");
    return 0;
}