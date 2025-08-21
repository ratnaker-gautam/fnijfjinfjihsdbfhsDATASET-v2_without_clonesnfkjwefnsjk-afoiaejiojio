//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 21
#define SERVER_IP "192.168.1.2"

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr;
    struct sockaddr_in cli_addr;
    char buffer[1024];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        printf("Socket creation failed\n");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(SERVER_IP);
    serv_addr.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Connection failed\n");
        exit(1);
    }

    printf("Connected to server\n");

    while (1) {
        memset(buffer, 0, sizeof(buffer));
        printf("Enter command: ");
        fgets(buffer, sizeof(buffer), stdin);

        if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
            printf("Send failed\n");
            exit(1);
        }

        n = recv(sockfd, buffer, sizeof(buffer), 0);

        if (n < 0) {
            printf("Receive failed\n");
            exit(1);
        }

        printf("Server response: %s", buffer);
    }

    close(sockfd);
    return 0;
}