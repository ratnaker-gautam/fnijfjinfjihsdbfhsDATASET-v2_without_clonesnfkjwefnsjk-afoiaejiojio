//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <unistd.h>

#define PORT 8080

int main(int argc, char* argv[]) {
    int sockfd, clientfd, read_size;
    struct sockaddr_in servaddr;
    char buffer[1024];

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        return 1;
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr*)&servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        return 1;
    }

    if (listen(sockfd, 5) == -1) {
        perror("listen");
        return 1;
    }

    printf("Waiting for connections on port %d\n", PORT);

    while (1) {
        clientfd = accept(sockfd, (struct sockaddr*)&servaddr, (socklen_t*)&servaddr);
        if (clientfd == -1) {
            perror("accept");
        } else {
            read_size = recv(clientfd, buffer, 1024, 0);
            if (read_size > 0) {
                printf("Received message from client: %s\n", buffer);
                send(clientfd, buffer, read_size, 0);
            } else if (read_size == 0) {
                printf("Client disconnected\n");
                close(clientfd);
            } else {
                perror("recv");
            }
        }
    }

    return 0;
}