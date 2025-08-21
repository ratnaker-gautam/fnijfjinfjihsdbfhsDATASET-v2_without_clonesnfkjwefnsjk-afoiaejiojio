//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SMTP_PORT 25

int main() {
    // Recipient's email address
    char to[] = "recipient@example.com";
    // Sender's email address
    char from[] = "sender@example.com";
    // Email subject
    char subject[] = "Test Email";
    // Email body
    char body[] = "This is a test email.\nPlease ignore this.";

    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    // Connect to the SMTP server
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        return 1;
    }

    // Read the server's greeting
    char buf[1024];
    int n = recv(sock, buf, sizeof(buf), 0);
    if (n < 0) {
        perror("recv");
        return 1;
    }

    // Send the HELO command
    sprintf(buf, "HELO %s\r\n", "localhost");
    n = send(sock, buf, strlen(buf), 0);
    if (n < 0) {
        perror("send");
        return 1;
    }

    // Read the server's response
    n = recv(sock, buf, sizeof(buf), 0);
    if (n < 0) {
        perror("recv");
        return 1;
    }

    // Send the MAIL FROM command
    sprintf(buf, "MAIL FROM: <%s>\r\n", from);
    n = send(sock, buf, strlen(buf), 0);
    if (n < 0) {
        perror("send");
        return 1;
    }

    // Read the server's response
    n = recv(sock, buf, sizeof(buf), 0);
    if (n < 0) {
        perror("recv");
        return 1;
    }

    // Send the RCPT TO command
    sprintf(buf, "RCPT TO: <%s>\r\n", to);
    n = send(sock, buf, strlen(buf), 0);
    if (n < 0) {
        perror("send");
        return 1;
    }

    // Read the server's response
    n = recv(sock, buf, sizeof(buf), 0);
    if (n < 0) {
        perror("recv");
        return 1;
    }

    // Send the DATA command
    n = send(sock, "DATA\r\n", 5, 0);
    if (n < 0) {
        perror("send");
        return 1;
    }

    // Read the server's response
    n = recv(sock, buf, sizeof(buf), 0);
    if (n < 0) {
        perror("recv");
        return 1;
    }

    // Send the email headers
    sprintf(buf, "From: %s\r\n", from);
    n = send(sock, buf, strlen(buf), 0);
    if (n < 0) {
        perror("send");
        return 1;
    }

    sprintf(buf, "To: %s\r\n", to);
    n = send(sock, buf, strlen(buf), 0);
    if (n < 0) {
        perror("send");
        return 1;
    }

    sprintf(buf, "Subject: %s\r\n", subject);
    n = send(sock, buf, strlen(buf), 0);
    if (n < 0) {
        perror("send");
        return 1;
    }

    // Send the email body
    n = send(sock, "\r\n", 2, 0);
    if (n < 0) {
        perror("send");
        return 1;
    }

    n = send(sock, body, strlen(body), 0);
    if (n < 0) {
        perror("send");
        return 1;
    }

    // Send the "." to indicate the end of the email
    n = send(sock, ".\r\n", 3, 0);
    if (n < 0) {
        perror("send");
        return 1;
    }

    // Read the server's response
    n = recv(sock, buf, sizeof(buf), 0);
    if (n < 0) {
        perror("recv");
        return 1;
    }

    // Send the QUIT command
    n = send(sock, "QUIT\r\n", 6, 0);
    if (n < 0) {
        perror("send");
        return 1;
    }

    // Close the socket
    close(sock);

    return 0;
}