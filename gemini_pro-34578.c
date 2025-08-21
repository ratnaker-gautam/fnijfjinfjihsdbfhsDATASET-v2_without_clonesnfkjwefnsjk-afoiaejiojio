//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define SMTP_PORT 25

int main() {
    // Create a socket for connecting to the SMTP server
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    // Set up the SMTP server address and port
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(SMTP_PORT);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the SMTP server
    if (connect(sock, (struct sockaddr *) &addr, sizeof(addr)) < 0) {
        perror("connect");
        return 1;
    }

    // Read the greeting from the SMTP server
    char greeting[512];
    if (recv(sock, greeting, sizeof(greeting) - 1, 0) < 0) {
        perror("recv");
        return 1;
    }

    // Send the HELO command to the SMTP server
    char helo[512];
    snprintf(helo, sizeof(helo), "HELO %s\r\n", "localhost");
    if (send(sock, helo, strlen(helo), 0) < 0) {
        perror("send");
        return 1;
    }

    // Read the response from the SMTP server
    char response[512];
    if (recv(sock, response, sizeof(response) - 1, 0) < 0) {
        perror("recv");
        return 1;
    }

    // Send the MAIL FROM command to the SMTP server
    char mail_from[512];
    snprintf(mail_from, sizeof(mail_from), "MAIL FROM: <%s>\r\n", "sender@example.com");
    if (send(sock, mail_from, strlen(mail_from), 0) < 0) {
        perror("send");
        return 1;
    }

    // Read the response from the SMTP server
    if (recv(sock, response, sizeof(response) - 1, 0) < 0) {
        perror("recv");
        return 1;
    }

    // Send the RCPT TO command to the SMTP server
    char rcpt_to[512];
    snprintf(rcpt_to, sizeof(rcpt_to), "RCPT TO: <%s>\r\n", "recipient@example.com");
    if (send(sock, rcpt_to, strlen(rcpt_to), 0) < 0) {
        perror("send");
        return 1;
    }

    // Read the response from the SMTP server
    if (recv(sock, response, sizeof(response) - 1, 0) < 0) {
        perror("recv");
        return 1;
    }

    // Send the DATA command to the SMTP server
    char data[512];
    snprintf(data, sizeof(data), "DATA\r\n");
    if (send(sock, data, strlen(data), 0) < 0) {
        perror("send");
        return 1;
    }

    // Read the response from the SMTP server
    if (recv(sock, response, sizeof(response) - 1, 0) < 0) {
        perror("recv");
        return 1;
    }

    // Send the email body to the SMTP server
    char body[] = "Hello world!\n";
    if (send(sock, body, strlen(body), 0) < 0) {
        perror("send");
        return 1;
    }

    // Send the end of data marker to the SMTP server
    char dot[512];
    snprintf(dot, sizeof(dot), ".\r\n");
    if (send(sock, dot, strlen(dot), 0) < 0) {
        perror("send");
        return 1;
    }

    // Read the response from the SMTP server
    if (recv(sock, response, sizeof(response) - 1, 0) < 0) {
        perror("recv");
        return 1;
    }

    // Send the QUIT command to the SMTP server
    char quit[512];
    snprintf(quit, sizeof(quit), "QUIT\r\n");
    if (send(sock, quit, strlen(quit), 0) < 0) {
        perror("send");
        return 1;
    }

    // Read the response from the SMTP server
    if (recv(sock, response, sizeof(response) - 1, 0) < 0) {
        perror("recv");
        return 1;
    }

    // Close the socket
    close(sock);

    return 0;
}