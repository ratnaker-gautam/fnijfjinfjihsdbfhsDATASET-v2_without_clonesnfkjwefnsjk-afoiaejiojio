//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

#define PORT 8080

int main() {
    int sockfd, clientfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 3);
    clientfd = accept(sockfd, (struct sockaddr *)&client_addr, (socklen_t*)&n);

    while (1) {
        bzero(buffer, sizeof(buffer));
        n = recv(clientfd, buffer, sizeof(buffer), 0);
        if (n < 0) {
            perror("recv failed");
            exit(EXIT_FAILURE);
        }
        printf("%s", buffer);
        bzero(buffer, sizeof(buffer));
        n = send(clientfd, buffer, sizeof(buffer), 0);
        if (n < 0) {
            perror("send failed");
            exit(EXIT_FAILURE);
        }
        printf("%s", buffer);
    }

    return 0;
}