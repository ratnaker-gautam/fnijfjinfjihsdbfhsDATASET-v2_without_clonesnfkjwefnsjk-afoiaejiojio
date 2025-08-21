//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <time.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in servaddr;
    struct hostent *server;
    char buffer[BUF_SIZE];
    int n;
    time_t now;

    if (argc!= 4) {
        printf("Usage: %s <server> <port> <message>\n", argv[0]);
        return 1;
    }

    now = time(NULL);
    sprintf(buffer, "Date: %s\r\n", ctime(&now));

    strcat(buffer, "To: recipient@example.com\r\n");
    strcat(buffer, "From: sender@example.com\r\n");
    strcat(buffer, "Subject: Test message\r\n\r\n");
    strcat(buffer, argv[3]);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error opening socket\n");
        return 1;
    }

    server = gethostbyname(argv[1]);
    if (server == NULL) {
        printf("Error resolving hostname\n");
        return 1;
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    memcpy(&servaddr.sin_addr, server->h_addr, server->h_length);
    servaddr.sin_port = htons(atoi(argv[2]));

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        printf("Error connecting to server\n");
        return 1;
    }

    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        printf("Error sending message\n");
        return 1;
    }

    if (shutdown(sockfd, SHUT_WR) < 0) {
        printf("Error shutting down socket\n");
        return 1;
    }

    n = recv(sockfd, buffer, BUF_SIZE, 0);
    if (n < 0) {
        printf("Error receiving response\n");
        return 1;
    }

    printf("Server response:\n%s", buffer);

    close(sockfd);
    return 0;
}