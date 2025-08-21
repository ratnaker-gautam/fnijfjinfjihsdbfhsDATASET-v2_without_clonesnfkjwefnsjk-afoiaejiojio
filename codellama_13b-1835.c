//Code Llama-13B DATASET v1.0 Category: Building a SMTP Client ; Style: brave
// SMTP Client Example Program

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SMTP_PORT 25
#define BUFSIZE 1024

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <host> <message>\n", argv[0]);
        return 1;
    }

    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        return 1;
    }

    // Set up the address structure
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(SMTP_PORT);
    if (inet_pton(AF_INET, argv[1], &addr.sin_addr) != 1) {
        perror("inet_pton");
        return 1;
    }

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("connect");
        return 1;
    }

    // Send the HELO command
    char buf[BUFSIZE];
    snprintf(buf, sizeof(buf), "HELO %s\r\n", argv[1]);
    if (send(sock, buf, strlen(buf), 0) == -1) {
        perror("send");
        return 1;
    }

    // Receive the server response
    if (recv(sock, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return 1;
    }
    printf("Received: %s\n", buf);

    // Send the MAIL command
    snprintf(buf, sizeof(buf), "MAIL FROM:<%s>\r\n", argv[2]);
    if (send(sock, buf, strlen(buf), 0) == -1) {
        perror("send");
        return 1;
    }

    // Receive the server response
    if (recv(sock, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return 1;
    }
    printf("Received: %s\n", buf);

    // Send the RCPT command
    snprintf(buf, sizeof(buf), "RCPT TO:<%s>\r\n", argv[2]);
    if (send(sock, buf, strlen(buf), 0) == -1) {
        perror("send");
        return 1;
    }

    // Receive the server response
    if (recv(sock, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return 1;
    }
    printf("Received: %s\n", buf);

    // Send the DATA command
    if (send(sock, "DATA\r\n", 5, 0) == -1) {
        perror("send");
        return 1;
    }

    // Receive the server response
    if (recv(sock, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return 1;
    }
    printf("Received: %s\n", buf);

    // Send the message
    snprintf(buf, sizeof(buf), "%s\r\n.\r\n", argv[2]);
    if (send(sock, buf, strlen(buf), 0) == -1) {
        perror("send");
        return 1;
    }

    // Receive the server response
    if (recv(sock, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return 1;
    }
    printf("Received: %s\n", buf);

    // Send the QUIT command
    if (send(sock, "QUIT\r\n", 5, 0) == -1) {
        perror("send");
        return 1;
    }

    // Receive the server response
    if (recv(sock, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return 1;
    }
    printf("Received: %s\n", buf);

    // Close the socket
    close(sock);

    return 0;
}