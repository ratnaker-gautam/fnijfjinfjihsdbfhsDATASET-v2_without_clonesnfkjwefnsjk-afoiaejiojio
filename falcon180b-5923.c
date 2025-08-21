//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SERVER "127.0.0.1"
#define PORT 25
#define BUFFER_SIZE 1024

// Function to send email
void send_email(int sock) {
    char buffer[BUFFER_SIZE];
    char *message = "To: recipient@example.com\r\n"
                    "From: sender@example.com\r\n"
                    "Subject: Test Email\r\n"
                    "\r\n"
                    "Hello, this is a test email.\r\n";

    // Send HELO command
    send(sock, "HELO example.com\r\n", strlen("HELO example.com\r\n"), 0);

    // Send MAIL FROM command
    send(sock, "MAIL FROM: sender@example.com\r\n", strlen("MAIL FROM: sender@example.com\r\n"), 0);

    // Send RCPT TO command
    send(sock, "RCPT TO: recipient@example.com\r\n", strlen("RCPT TO: recipient@example.com\r\n"), 0);

    // Send DATA command
    send(sock, "DATA\r\n", strlen("DATA\r\n"), 0);

    // Send email message
    send(sock, message, strlen(message), 0);

    // Send '.' to end email message
    send(sock, ".\r\n", strlen(".\r\n"), 0);

    // Close connection
    close(sock);
}

// Function to establish connection with SMTP server
int establish_connection(char *server, int port) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock == -1) {
        printf("Error creating socket.\n");
        return -1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, server, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server.\n");
        close(sock);
        return -1;
    }

    return sock;
}

int main() {
    int sock = establish_connection(SERVER, PORT);

    if (sock!= -1) {
        send_email(sock);
    }

    return 0;
}