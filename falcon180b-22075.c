//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define BACKLOG 10
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main() {
    int sockfd, newsockfd, maxfd;
    struct sockaddr_in server_addr, client_addr;
    int opt = 1;
    char buffer[BUFFER_SIZE];
    int addrlen = sizeof(client_addr);

    fd_set master_fds, read_fds;

    FD_ZERO(&master_fds);
    FD_ZERO(&read_fds);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        printf("Error setting socket option\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(sockfd, BACKLOG) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    FD_SET(sockfd, &master_fds);
    maxfd = sockfd;

    while (1) {
        read_fds = master_fds;

        if (select(maxfd + 1, &read_fds, NULL, NULL, NULL) == -1) {
            printf("Error with select\n");
            exit(1);
        }

        for (int i = 0; i <= maxfd; i++) {
            if (FD_ISSET(i, &read_fds)) {
                if (i == sockfd) {
                    addrlen = sizeof(client_addr);
                    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &addrlen);

                    if (newsockfd == -1) {
                        printf("Error accepting connection\n");
                        exit(1);
                    }

                    FD_SET(newsockfd, &master_fds);
                    maxfd = newsockfd;

                    printf("New client connected with socket fd %d\n", newsockfd);
                } else {
                    memset(buffer, 0, BUFFER_SIZE);
                    int bytes_received = recv(i, buffer, BUFFER_SIZE, 0);

                    if (bytes_received <= 0) {
                        close(i);
                        FD_CLR(i, &master_fds);
                        printf("Client disconnected with socket fd %d\n", i);
                    } else {
                        send(i, buffer, bytes_received, 0);
                    }
                }
            }
        }
    }

    return 0;
}