//Falcon-180B DATASET v1.0 Category: Firewall ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFSIZE 1024
#define PORT 8080
#define ALLOWED_IPS "192.168.1.2,10.0.0.3"

int main(int argc, char *argv[]) {
    int sockfd, clientfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFSIZE];
    char *token;
    int allowed = 0;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(sockfd, 5) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    while (1) {
        memset(buffer, 0, BUFSIZE);
        socklen_t addr_size = sizeof(client_addr);
        clientfd = accept(sockfd, (struct sockaddr *)&client_addr, &addr_size);

        if (clientfd == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        inet_ntop(AF_INET, &client_addr.sin_addr, buffer, BUFSIZE);
        printf("Connection from %s\n", buffer);

        token = strtok(ALLOWED_IPS, ",");
        while (token!= NULL) {
            if (strcmp(buffer, token) == 0) {
                allowed = 1;
                break;
            }
            token = strtok(NULL, ",");
        }

        if (allowed == 0) {
            send(clientfd, "Access denied\n", strlen("Access denied\n"), 0);
            close(clientfd);
            continue;
        }

        while (1) {
            bzero(buffer, BUFSIZE);
            int bytes_received = recv(clientfd, buffer, BUFSIZE, 0);

            if (bytes_received <= 0) {
                printf("Client disconnected\n");
                break;
            }

            printf("Received message: %s\n", buffer);

            if (strcmp(buffer, "exit") == 0) {
                break;
            }
        }

        close(clientfd);
    }

    return 0;
}