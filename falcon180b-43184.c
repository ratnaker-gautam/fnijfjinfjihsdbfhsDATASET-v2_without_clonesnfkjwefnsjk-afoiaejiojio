//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#define BUFFER_SIZE 1024
#define SERVER_PORT 25
#define SERVER_NAME "smtp.example.com"

int main() {
    int sockfd, n;
    struct sockaddr_in servaddr;
    char buffer[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == -1) {
        printf("Error: Unable to create socket\n");
        exit(1);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_NAME, &servaddr.sin_addr);

    if (connect(sockfd, (struct sockaddr*)&servaddr, sizeof(servaddr)) == -1) {
        printf("Error: Unable to connect to server\n");
        exit(1);
    }

    printf("Connected to SMTP server\n");

    while (1) {
        printf("Enter command (QUIT to exit): ");
        fgets(buffer, BUFFER_SIZE, stdin);
        n = strlen(buffer);

        if (n > 0 && strcasecmp(buffer, "QUIT") == 0) {
            break;
        }

        send(sockfd, buffer, n, 0);

        memset(buffer, 0, BUFFER_SIZE);
        n = recv(sockfd, buffer, BUFFER_SIZE, 0);

        printf("Server response: %s", buffer);
    }

    close(sockfd);
    return 0;
}