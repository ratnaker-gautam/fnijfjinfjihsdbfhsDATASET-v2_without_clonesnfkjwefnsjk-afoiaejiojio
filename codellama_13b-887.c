//Code Llama-13B DATASET v1.0 Category: Simple Web Server ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 10

int main(int argc, char *argv[]) {
    int sockfd, new_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addrlen = sizeof(client_addr);
    char buffer[1024] = {0};

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    if (listen(sockfd, BACKLOG) < 0) {
        perror("listen failed");
        exit(1);
    }

    while (1) {
        if ((new_fd = accept(sockfd, (struct sockaddr *)&client_addr, &addrlen)) < 0) {
            perror("accept failed");
            exit(1);
        }

        printf("New connection accepted\n");

        while (1) {
            memset(buffer, 0, 1024);
            int n = recv(new_fd, buffer, 1024, 0);
            if (n < 0) {
                perror("recv failed");
                break;
            }
            if (n == 0) {
                printf("Client disconnected\n");
                break;
            }
            printf("Client message: %s\n", buffer);
        }

        close(new_fd);
    }

    close(sockfd);

    return 0;
}