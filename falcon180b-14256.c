//Falcon-180B DATASET v1.0 Category: Networking ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define PORT 8080
#define BACKLOG 5
#define TRUE 1
#define FALSE 0
#define SERVER_IP "127.0.0.1"
#define SERVER_PORT 8080

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, addrlen;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];
    int opt = TRUE;
    int addrlen_client = sizeof(client_addr);
    int addrlen_server = sizeof(server_addr);

    if (argc!= 3) {
        printf("Usage:./client <IP Address> <Port Number>\n");
        exit(0);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error: socket creation failed\n");
        exit(0);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);
    server_addr.sin_port = htons(SERVER_PORT);

    if (connect(sockfd, (struct sockaddr *)&server_addr, addrlen_server) == -1) {
        printf("Error: connection failed\n");
        exit(0);
    }

    printf("Connected to server\n");

    while (opt) {
        bzero(buffer, 1024);
        fgets(buffer, 1024, stdin);
        send(sockfd, buffer, strlen(buffer), 0);

        bzero(buffer, 1024);
        recv(sockfd, buffer, 1024, 0);
        printf("Server: %s", buffer);

        if (strcmp(buffer, "bye") == 0) {
            opt = FALSE;
        }
    }

    close(sockfd);
    exit(0);
}