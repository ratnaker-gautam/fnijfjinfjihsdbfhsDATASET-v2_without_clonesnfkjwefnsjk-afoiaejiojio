//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <ctype.h>

#define MAX_LINE 1024
#define SERVER_PORT 25
#define SERVER_ADDRESS "smtp.gmail.com"

int main() {
    int sockfd, n;
    struct sockaddr_in server_addr;
    char buffer[MAX_LINE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_ADDRESS, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    while (1) {
        printf("Enter command: ");
        fgets(buffer, MAX_LINE, stdin);
        send(sockfd, buffer, strlen(buffer), 0);

        bzero(buffer, MAX_LINE);
        n = recv(sockfd, buffer, MAX_LINE, 0);
        if (n <= 0) {
            printf("Error receiving data\n");
            exit(1);
        }
        printf("Received data: %s", buffer);
    }

    close(sockfd);
    return 0;
}