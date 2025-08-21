//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int server_fd, client_fd, addr_len;
    struct sockaddr_in server_addr, client_addr;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Error opening socket");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(12345);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 5) < 0) {
        perror("Error listening on socket");
        exit(EXIT_FAILURE);
    }

    client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addr_len);
    if (client_fd < 0) {
        perror("Error accepting client");
        exit(EXIT_FAILURE);
    }

    printf("Connection from %s\n", inet_ntoa(client_addr.sin_addr));

    while (1) {
        char buffer[1024];
        int n = read(client_fd, buffer, sizeof(buffer));
        if (n < 0) {
            perror("Error reading from socket");
            exit(EXIT_FAILURE);
        }

        printf("%s\n", buffer);

        char response[1024];
        sprintf(response, "Hello, world!");

        if (write(client_fd, response, sizeof(response)) < 0) {
            perror("Error writing to socket");
            exit(EXIT_FAILURE);
        }
    }

    close(client_fd);
    close(server_fd);
    return 0;
}