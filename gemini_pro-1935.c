//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SMTP_PORT   25
#define SMTP_BANNER "220"
#define SMTP_OK     "250"
#define SMTP_QUIT   "221"
#define SMTP_DATA   "354"

int main(int argc, char *argv[])
{
    int sock, ret;
    struct sockaddr_in server;
    char buffer[1024], *msg;

    if (argc != 3) {
        printf("Usage: %s <server> <message>\n", argv[0]);
        return 1;
    }

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        return 1;
    }

    // Connect to the server
    server.sin_family = AF_INET;
    server.sin_port = htons(SMTP_PORT);
    server.sin_addr.s_addr = inet_addr(argv[1]);
    ret = connect(sock, (struct sockaddr *)&server, sizeof(server));
    if (ret == -1) {
        perror("connect");
        return 1;
    }

    // Receive the banner
    ret = recv(sock, buffer, sizeof(buffer), 0);
    if (ret == -1) {
        perror("recv");
        return 1;
    }

    // Check if the banner is correct
    if (strncmp(buffer, SMTP_BANNER, strlen(SMTP_BANNER)) != 0) {
        printf("Invalid banner: %s\n", buffer);
        return 1;
    }

    // Send the HELO command
    sprintf(buffer, "HELO %s\r\n", argv[1]);
    ret = send(sock, buffer, strlen(buffer), 0);
    if (ret == -1) {
        perror("send");
        return 1;
    }

    // Receive the response
    ret = recv(sock, buffer, sizeof(buffer), 0);
    if (ret == -1) {
        perror("recv");
        return 1;
    }

    // Check if the response is correct
    if (strncmp(buffer, SMTP_OK, strlen(SMTP_OK)) != 0) {
        printf("Invalid response: %s\n", buffer);
        return 1;
    }

    // Send the MAIL FROM command
    sprintf(buffer, "MAIL FROM: <%s>\r\n", "your@email.com");
    ret = send(sock, buffer, strlen(buffer), 0);
    if (ret == -1) {
        perror("send");
        return 1;
    }

    // Receive the response
    ret = recv(sock, buffer, sizeof(buffer), 0);
    if (ret == -1) {
        perror("recv");
        return 1;
    }

    // Check if the response is correct
    if (strncmp(buffer, SMTP_OK, strlen(SMTP_OK)) != 0) {
        printf("Invalid response: %s\n", buffer);
        return 1;
    }

    // Send the RCPT TO command
    sprintf(buffer, "RCPT TO: <%s>\r\n", "receiver@email.com");
    ret = send(sock, buffer, strlen(buffer), 0);
    if (ret == -1) {
        perror("send");
        return 1;
    }

    // Receive the response
    ret = recv(sock, buffer, sizeof(buffer), 0);
    if (ret == -1) {
        perror("recv");
        return 1;
    }

    // Check if the response is correct
    if (strncmp(buffer, SMTP_OK, strlen(SMTP_OK)) != 0) {
        printf("Invalid response: %s\n", buffer);
        return 1;
    }

    // Send the DATA command
    ret = send(sock, "DATA\r\n", strlen("DATA\r\n"), 0);
    if (ret == -1) {
        perror("send");
        return 1;
    }

    // Receive the response
    ret = recv(sock, buffer, sizeof(buffer), 0);
    if (ret == -1) {
        perror("recv");
        return 1;
    }

    // Check if the response is correct
    if (strncmp(buffer, SMTP_DATA, strlen(SMTP_DATA)) != 0) {
        printf("Invalid response: %s\n", buffer);
        return 1;
    }

    // Send the message
    msg = argv[2];
    while (*msg != '\0') {
        ret = send(sock, msg, strlen(msg), 0);
        if (ret == -1) {
            perror("send");
            return 1;
        }
        msg += strlen(msg);
    }

    // Send the end of message marker
    ret = send(sock, "\r\n.\r\n", strlen("\r\n.\r\n"), 0);
    if (ret == -1) {
        perror("send");
        return 1;
    }

    // Receive the response
    ret = recv(sock, buffer, sizeof(buffer), 0);
    if (ret == -1) {
        perror("recv");
        return 1;
    }

    // Check if the response is correct
    if (strncmp(buffer, SMTP_OK, strlen(SMTP_OK)) != 0) {
        printf("Invalid response: %s\n", buffer);
        return 1;
    }

    // Send the QUIT command
    ret = send(sock, "QUIT\r\n", strlen("QUIT\r\n"), 0);
    if (ret == -1) {
        perror("send");
        return 1;
    }

    // Receive the response
    ret = recv(sock, buffer, sizeof(buffer), 0);
    if (ret == -1) {
        perror("recv");
        return 1;
    }

    // Check if the response is correct
    if (strncmp(buffer, SMTP_QUIT, strlen(SMTP_QUIT)) != 0) {
        printf("Invalid response: %s\n", buffer);
        return 1;
    }

    // Close the socket
    close(sock);

    return 0;
}