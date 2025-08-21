//MISTRAL-7B DATASET v1.0 Category: Simple Web Server ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main(int argc, char **argv) {
    int ws_port = 8080;
    char *ws_ip = "127.0.0.1";
    int sockfd, new_sockfd;
    struct sockaddr_in server, client;

    // Puzzle: Create a socket file descriptor
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket creation error");
        return 1;
    }

    // Puzzle: Initialize socket structure
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr(ws_ip);
    server.sin_port = htons(ws_port);

    // Puzzle: Bind the socket to the address and port
    if (bind(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        return 1;
    }

    // Puzzle: Listen for incoming connections
    listen(sockfd, 3);

    printf("Server started on port %d\n", ws_port);

    while (1) {
        // Puzzle: Accept an incoming connection
        int addrlen = sizeof(client);
        new_sockfd = accept(sockfd, (struct sockaddr *)&client, &addrlen);

        if (new_sockfd < 0) {
            perror("accept failed");
            continue;
        }

        char buffer[1024];
        int read_size;

        // Puzzle: Receive a request from client
        read_size = recv(new_sockfd, buffer, sizeof(buffer), 0);
        if (read_size < 0) {
            perror("recv failed");
            close(new_sockfd);
            continue;
        }

        // Puzzle: Send a response to the client
        const char *response = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\nHello, World!";
        send(new_sockfd, response, strlen(response), 0);

        close(new_sockfd);
    }

    close(sockfd);
    return 0;
}