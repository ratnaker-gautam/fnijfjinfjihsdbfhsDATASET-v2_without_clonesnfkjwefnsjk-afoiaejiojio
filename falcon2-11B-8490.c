//Falcon2-11B DATASET v1.0 Category: Networking ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

void handle_client(int sockfd, char* buffer) {
    int len = recv(sockfd, buffer, sizeof(buffer), 0);
    if (len > 0) {
        printf("Received data: %s\n", buffer);
    } else if (len == 0) {
        printf("Connection closed by client.\n");
        close(sockfd);
    } else {
        printf("Error receiving data.\n");
        close(sockfd);
    }
}

int main() {
    int sockfd, portno;
    struct sockaddr_in serv_addr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    portno = 8080;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr*) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error binding socket");
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, 5) < 0) {
        perror("Error listening on socket");
        exit(EXIT_FAILURE);
    }

    while (1) {
        sockfd = accept(sockfd, (struct sockaddr*) NULL, NULL);
        if (sockfd < 0) {
            perror("Error accepting connection");
            exit(EXIT_FAILURE);
        }
        printf("Connected to client.\n");

        while (1) {
            handle_client(sockfd, buffer);
        }
    }
}