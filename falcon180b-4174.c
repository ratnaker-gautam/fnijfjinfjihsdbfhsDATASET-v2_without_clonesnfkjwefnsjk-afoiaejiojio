//Falcon-180B DATASET v1.0 Category: Networking ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BACKLOG 5

void die(const char* msg) {
    perror(msg);
    exit(1);
}

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size = sizeof(client_addr);
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        die("socket failed");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        die("bind failed");
    }

    if (listen(sockfd, BACKLOG) == -1) {
        die("listen failed");
    }

    printf("Server is listening on port %d\n", PORT);

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr*)&client_addr, &addr_size);
        if (newsockfd == -1) {
            die("accept failed");
        }

        printf("New connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            memset(buffer, 0, sizeof(buffer));
            int bytes_read = recv(newsockfd, buffer, sizeof(buffer), 0);
            if (bytes_read <= 0) {
                break;
            }

            printf("Received message: %s\n", buffer);

            if (strcmp(buffer, "quit") == 0) {
                break;
            }

            send(newsockfd, buffer, strlen(buffer), 0);
        }

        close(newsockfd);
    }

    close(sockfd);
    return 0;
}