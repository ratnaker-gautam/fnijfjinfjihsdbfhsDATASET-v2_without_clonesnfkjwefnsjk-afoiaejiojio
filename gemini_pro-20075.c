//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

int main(void)
{
    int sock;
    struct sockaddr_in addr;
    char buf[1024];

    // Create a socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        return -1;
    }

    // Fill in the address of the server
    addr.sin_family = AF_INET;
    addr.sin_port = htons(25); // SMTP port
    addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Localhost

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("connect");
        return -1;
    }

    // Send the HELO command
    if (send(sock, "HELO localhost\r\n", 16, 0) < 0) {
        perror("send");
        return -1;
    }

    // Receive the response
    if (recv(sock, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        return -1;
    }

    // Print the response
    printf("%s", buf);

    // Send the MAIL FROM command
    if (send(sock, "MAIL FROM: <me@example.com>\r\n", 30, 0) < 0) {
        perror("send");
        return -1;
    }

    // Receive the response
    if (recv(sock, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        return -1;
    }

    // Print the response
    printf("%s", buf);

    // Send the RCPT TO command
    if (send(sock, "RCPT TO: <you@example.com>\r\n", 29, 0) < 0) {
        perror("send");
        return -1;
    }

    // Receive the response
    if (recv(sock, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        return -1;
    }

    // Print the response
    printf("%s", buf);

    // Send the DATA command
    if (send(sock, "DATA\r\n", 6, 0) < 0) {
        perror("send");
        return -1;
    }

    // Receive the response
    if (recv(sock, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        return -1;
    }

    // Print the response
    printf("%s", buf);

    // Send the email body
    if (send(sock, "This is an email.\r\n", 18, 0) < 0) {
        perror("send");
        return -1;
    }

    // Send the dot to indicate the end of the email
    if (send(sock, ".\r\n", 3, 0) < 0) {
        perror("send");
        return -1;
    }

    // Receive the response
    if (recv(sock, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        return -1;
    }

    // Print the response
    printf("%s", buf);

    // Send the QUIT command
    if (send(sock, "QUIT\r\n", 6, 0) < 0) {
        perror("send");
        return -1;
    }

    // Receive the response
    if (recv(sock, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        return -1;
    }

    // Print the response
    printf("%s", buf);

    // Close the socket
    if (close(sock) < 0) {
        perror("close");
        return -1;
    }

    return 0;
}