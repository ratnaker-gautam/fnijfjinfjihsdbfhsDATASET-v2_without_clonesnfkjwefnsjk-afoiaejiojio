//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define MAX_LINE_LENGTH 1024
#define SERVER_PORT 25
#define SERVER_NAME "localhost"
#define USERNAME "username"
#define PASSWORD "password"
#define FROM_EMAIL "from@example.com"
#define TO_EMAIL "to@example.com"
#define SUBJECT "Test Email"
#define BODY "This is a test email sent using SMTP client."

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[MAX_LINE_LENGTH];
    char *username = USERNAME;
    char *password = PASSWORD;
    char *from_email = FROM_EMAIL;
    char *to_email = TO_EMAIL;
    char *subject = SUBJECT;
    char *body = BODY;

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Connect to server
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_NAME);
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(2);
    }

    // Send HELO command
    send(sock, "HELO localhost\r\n", strlen("HELO localhost\r\n"), 0);

    // Send EHLO command
    send(sock, "EHLO localhost\r\n", strlen("EHLO localhost\r\n"), 0);

    // Authenticate with username and password
    sprintf(buffer, "AUTH LOGIN\r\n");
    send(sock, buffer, strlen(buffer), 0);
    sprintf(buffer, "%s\r\n", username);
    send(sock, buffer, strlen(buffer), 0);
    sprintf(buffer, "%s\r\n", password);
    send(sock, buffer, strlen(buffer), 0);

    // Send MAIL FROM command
    sprintf(buffer, "MAIL FROM:<%s>\r\n", from_email);
    send(sock, buffer, strlen(buffer), 0);

    // Send RCPT TO command
    sprintf(buffer, "RCPT TO:<%s>\r\n", to_email);
    send(sock, buffer, strlen(buffer), 0);

    // Send DATA command
    sprintf(buffer, "DATA\r\n");
    send(sock, buffer, strlen(buffer), 0);

    // Send email body
    sprintf(buffer, "Subject: %s\r\n", subject);
    send(sock, buffer, strlen(buffer), 0);
    sprintf(buffer, "\r\n");
    send(sock, buffer, strlen(buffer), 0);
    sprintf(buffer, "%s\r\n", body);
    send(sock, buffer, strlen(buffer), 0);
    sprintf(buffer, ".\r\n");
    send(sock, buffer, strlen(buffer), 0);

    // Close connection
    close(sock);

    return 0;
}