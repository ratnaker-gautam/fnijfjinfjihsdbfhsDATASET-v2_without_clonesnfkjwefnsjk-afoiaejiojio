//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define BUF_SIZE 1024

// Function to send email
void send_email(int sock, char *to, char *subject, char *message) {
    char buf[BUF_SIZE];
    sprintf(buf, "MAIL FROM:<%s>\r\n", "your_email@example.com");
    send(sock, buf, strlen(buf), 0);

    sprintf(buf, "RCPT TO:<%s>\r\n", to);
    send(sock, buf, strlen(buf), 0);

    sprintf(buf, "DATA\r\n");
    send(sock, buf, strlen(buf), 0);

    sprintf(buf, "Subject: %s\r\n", subject);
    send(sock, buf, strlen(buf), 0);

    sprintf(buf, "Content-Type: text/plain\r\n\r\n");
    send(sock, buf, strlen(buf), 0);

    send(sock, message, strlen(message), 0);

    sprintf(buf, ".\r\n");
    send(sock, buf, strlen(buf), 0);
}

// Function to connect to SMTP server and send email
void smtp_client(char *server, int port, char *to, char *subject, char *message) {
    int sock;
    struct sockaddr_in server_addr;

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set up server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, server, &server_addr.sin_addr);

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // Send email
    send_email(sock, to, subject, message);

    // Close socket
    close(sock);
}

int main() {
    // Example usage
    char *server = "smtp.gmail.com";
    int port = 587;
    char *to = "recipient@example.com";
    char *subject = "Test Email";
    char *message = "This is a test email sent using a C SMTP client.\n";

    smtp_client(server, port, to, subject, message);

    return 0;
}