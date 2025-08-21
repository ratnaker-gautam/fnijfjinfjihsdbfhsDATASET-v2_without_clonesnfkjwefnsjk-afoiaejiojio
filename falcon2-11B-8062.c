//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Function to create a TCP socket
int createSocket(int port) {
    int sockfd;
    struct sockaddr_in server_addr;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, 3) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    return sockfd;
}

// Function to accept a connection and read data from the client
void acceptConnection(int sockfd) {
    int clientfd;
    struct sockaddr_in client_addr;
    socklen_t clientlen;

    if ((clientfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen)) == -1) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    char buffer[1024];
    while (1) {
        int n = read(clientfd, buffer, sizeof(buffer));
        if (n <= 0) {
            break;
        }

        printf("Received: %s\n", buffer);
        send(clientfd, "ACK", 3, 0);
    }

    close(clientfd);
}

int main() {
    int sockfd;
    int port = 8080;

    sockfd = createSocket(port);
    acceptConnection(sockfd);

    close(sockfd);
    return 0;
}