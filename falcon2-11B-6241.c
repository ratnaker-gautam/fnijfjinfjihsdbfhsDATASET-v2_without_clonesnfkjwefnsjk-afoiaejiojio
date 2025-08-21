//Falcon2-11B DATASET v1.0 Category: Network Packet Monitoring ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

int main() {
    int server_fd, client_fd;
    int buffer_size = 1024;
    struct sockaddr_in server_address, client_address;
    char buffer[buffer_size];

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        perror("Error binding socket");
        exit(EXIT_FAILURE);
    }

    listen(server_fd, 5);

    while (1) {
        client_fd = accept(server_fd, (struct sockaddr*)&client_address, &buffer_size);
        if (client_fd < 0) {
            perror("Error accepting connection");
            exit(EXIT_FAILURE);
        }

        printf("Client connected: %s:%d\n", inet_ntoa(client_address.sin_addr), ntohs(client_address.sin_port));

        while (1) {
            if (recv(client_fd, buffer, buffer_size, 0) < 0) {
                perror("Error receiving data");
                exit(EXIT_FAILURE);
            }

            printf("Received data: %s\n", buffer);

            if (send(client_fd, buffer, strlen(buffer), 0) < 0) {
                perror("Error sending data");
                exit(EXIT_FAILURE);
            }

            printf("Sent data: %s\n", buffer);
        }
    }

    close(server_fd);
    close(client_fd);

    return 0;
}