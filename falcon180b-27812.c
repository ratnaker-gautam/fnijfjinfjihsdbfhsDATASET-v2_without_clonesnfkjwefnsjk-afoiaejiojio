//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    int sockfd;
    int newsockfd;
    struct sockaddr_in serv_addr;
    struct sockaddr_in cli_addr;
    char buffer[1024];
    int n;
    int portno = 8080;
    int opt = 1;
    int addrlen = sizeof(cli_addr);

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(1);
    }

    // Set options on the socket
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // Bind
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        exit(1);
    }

    while (1) {
        // Accept a connection
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&addrlen);
        if (newsockfd < 0) {
            perror("accept");
            exit(1);
        }

        printf("New connection on socket %d\n", newsockfd);

        // Send welcome message to client
        send(newsockfd, "Welcome to the server!\n", 25, 0);

        // Receive data from client
        while ((n = recv(newsockfd, buffer, 1024, 0)) > 0) {
            // Send data back to client
            send(newsockfd, buffer, n, 0);
        }

        // Close connection
        close(newsockfd);
    }

    return 0;
}