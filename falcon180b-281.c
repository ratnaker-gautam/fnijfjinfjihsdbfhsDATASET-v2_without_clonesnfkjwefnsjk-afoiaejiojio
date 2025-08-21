//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#define MAX_LINE 1024
#define MAX_HOST_NAME 256
#define MAX_USER_NAME 64
#define MAX_MESSAGE 1024

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in serveraddr;
    char *host = "localhost";
    char *user = "user";
    char *message = "This is a test message. ";
    char buffer[MAX_LINE];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(25);
    inet_pton(AF_INET, host, &serveraddr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) < 0) {
        perror("connect");
        exit(1);
    }

    fprintf(stdout, "Connected to server.\n");

    while ((n = read(sockfd, buffer, MAX_LINE)) > 0) {
        buffer[n] = '\0';
        fprintf(stdout, "Received: %s", buffer);
    }

    if (n < 0) {
        perror("read");
        exit(1);
    }

    fprintf(stdout, "Sending message...\n");

    snprintf(buffer, MAX_LINE, "HELO %s\r\n", host);
    send(sockfd, buffer, strlen(buffer), 0);

    snprintf(buffer, MAX_LINE, "AUTH LOGIN\r\n");
    send(sockfd, buffer, strlen(buffer), 0);

    snprintf(buffer, MAX_LINE, "%s\r\n", user);
    send(sockfd, buffer, strlen(buffer), 0);

    snprintf(buffer, MAX_LINE, "%s\r\n", message);
    send(sockfd, buffer, strlen(buffer), 0);

    fprintf(stdout, "Message sent.\n");

    close(sockfd);

    return 0;
}