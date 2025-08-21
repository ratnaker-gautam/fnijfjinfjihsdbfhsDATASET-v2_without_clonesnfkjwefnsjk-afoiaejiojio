//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 25
#define MAX_LINE 1024

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server;
    char buffer[MAX_LINE];

    // Connect to the SMTP server
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket.\n");
        exit(1);
    }

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    inet_pton(AF_INET, "smtp.example.com", &server.sin_addr);

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == -1) {
        printf("Error connecting to server.\n");
        close(sock);
        exit(1);
    }

    // Send HELO command
    send(sock, "HELO mydomain.com\r\n", strlen("HELO mydomain.com\r\n"), 0);

    // Send MAIL FROM command
    send(sock, "MAIL FROM: sender@mydomain.com\r\n", strlen("MAIL FROM: sender@mydomain.com\r\n"), 0);

    // Send RCPT TO command
    send(sock, "RCPT TO: recipient@example.com\r\n", strlen("RCPT TO: recipient@example.com\r\n"), 0);

    // Send DATA command
    send(sock, "DATA\r\n", strlen("DATA\r\n"), 0);

    // Send message body
    send(sock, "Subject: Test Message\r\n\r\nThis is a test message.\r\n.\r\n", strlen("Subject: Test Message\r\n\r\nThis is a test message.\r\n.\r\n"), 0);

    // Close connection
    close(sock);

    return 0;
}