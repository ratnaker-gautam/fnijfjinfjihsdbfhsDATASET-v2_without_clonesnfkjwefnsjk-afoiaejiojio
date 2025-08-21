//Code Llama-13B DATASET v1.0 Category: Building a SMTP Client ; Style: Cryptic
// Building a SMTP Client example program in a Cryptic style

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUF_SIZE 1024

int main(void) {
    // Initialize variables
    int sock, n;
    char *server = "smtp.gmail.com";
    char *port = "587";
    char *from = "your_email@gmail.com";
    char *to = "recipient_email@gmail.com";
    char *subject = "Test email";
    char *message = "This is a test email";
    char buffer[BUF_SIZE];

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);

    // Set server address
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(atoi(port));
    inet_pton(AF_INET, server, &server_addr.sin_addr);

    // Connect to server
    connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Send HELO command
    sprintf(buffer, "HELO %s\r\n", server);
    write(sock, buffer, strlen(buffer));

    // Send MAIL FROM command
    sprintf(buffer, "MAIL FROM:<%s>\r\n", from);
    write(sock, buffer, strlen(buffer));

    // Send RCPT TO command
    sprintf(buffer, "RCPT TO:<%s>\r\n", to);
    write(sock, buffer, strlen(buffer));

    // Send DATA command
    write(sock, "DATA\r\n", 5);

    // Send message
    sprintf(buffer, "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, message);
    write(sock, buffer, strlen(buffer));

    // Send QUIT command
    write(sock, "QUIT\r\n", 5);

    // Close socket
    close(sock);

    return 0;
}