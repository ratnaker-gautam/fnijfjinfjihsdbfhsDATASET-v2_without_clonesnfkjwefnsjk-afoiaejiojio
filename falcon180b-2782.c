//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno, clilen, i;
    char buffer[BUF_SIZE];
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set options on the socket
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    // Bind
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        // Accept a connection
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("New connection\n");

        // Send welcome message to client
        send(newsockfd, "Welcome to the server\n", strlen("Welcome to the server\n"), 0);

        // Receive data from client
        while (1) {
            bzero(buffer, BUF_SIZE);
            i = recv(newsockfd, buffer, BUF_SIZE, 0);
            if (i <= 0) {
                if (i == 0)
                    printf("Client disconnected\n");
                else
                    perror("recv");
                close(newsockfd);
                break;
            }

            printf("Received data: %s", buffer);

            // Send response back to client
            send(newsockfd, "Echo: ", strlen("Echo: "), 0);
            send(newsockfd, buffer, strlen(buffer), 0);
        }
    }

    return 0;
}