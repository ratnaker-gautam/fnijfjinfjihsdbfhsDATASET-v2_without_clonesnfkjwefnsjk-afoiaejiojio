//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

int main() {
    int sockfd, new_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_size;
    char buffer[1024];
    char request[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    if (listen(sockfd, 5) < 0) {
        perror("Error listening on socket");
        exit(1);
    }

    printf("Waiting for incoming connections...\n");

    while (1) {
        client_addr_size = sizeof(client_addr);
        new_fd = accept(sockfd, (struct sockaddr*)&client_addr, &client_addr_size);
        if (new_fd < 0) {
            perror("Error accepting connection");
            exit(1);
        }

        printf("Incoming connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            if (read(new_fd, request, sizeof(request)) <= 0) {
                printf("Client disconnected\n");
                close(new_fd);
                break;
            }

            printf("Received request: %s\n", request);

            // Perform firewall rules here

            if (strcmp(request, "DENY") == 0) {
                close(new_fd);
                printf("Request denied\n");
                break;
            }

            // Send response back to client
            sprintf(buffer, "OK\n");
            write(new_fd, buffer, strlen(buffer));
        }

        close(new_fd);
    }

    close(sockfd);
    return 0;
}