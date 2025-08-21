//MISTRAL-7B DATASET v1.0 Category: TCP/IP Programming ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void error_exit(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main(int argc, char const *argv[]) {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t server_len, client_len;
    char buffer[BUFFER_SIZE] = {0};

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP_ADDRESS>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Initialize the server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(argv[1]);
    server_addr.sin_port = htons(PORT);

    // Create a socket file descriptor
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        error_exit("socket");
    }

    // Bind the socket to the address and port
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        error_exit("bind");
    }

    // Listen for incoming connections
    listen(server_fd, 5);

    printf("Server is running on %s:%d\n", inet_ntoa(server_addr.sin_addr), PORT);

    while (1) {
        client_len = sizeof(client_addr);

        // Accept an incoming connection
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd == -1) {
            error_exit("accept");
        }

        printf("Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), client_addr.sin_port);

        // Receive data from the client
        ssize_t read_size;
        while ((read_size = recv(client_fd, buffer, BUFFER_SIZE, 0)) > 0) {
            printf("Received %ld bytes: %s\n", read_size, buffer);
            // Send data back to the client
            send(client_fd, buffer, read_size, 0);
        }

        if (read_size == 0) {
            printf("Client disconnected\n");
        } else if (read_size == -1) {
            error_exit("recv");
        }

        close(client_fd);
    }

    close(server_fd);
    return 0;
}