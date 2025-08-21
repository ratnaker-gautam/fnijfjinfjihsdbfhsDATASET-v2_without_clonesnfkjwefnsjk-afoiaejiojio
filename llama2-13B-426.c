//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>

#define PORT 8080

void check_ip(struct sockaddr_in *cli, int len);
void check_tcp(struct sockaddr_in *cli, int len);
void check_udp(struct sockaddr_in *cli, int len);

int main(int argc, char *argv[]) {
    int server_fd, client_fd;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[256];

    // Create server socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind server socket
    if (bind(server_fd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept incoming connection
        if ((client_fd = accept(server_fd, (struct sockaddr *)&client, &client_len)) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Check if client IP is 127.0.0.1
        check_ip(&client, client_len);

        // Read data from client
        read(client_fd, buffer, 256);

        // Check if client data is "Hello, Server!"
        if (strcmp(buffer, "Hello, Server!") != 0) {
            printf("Invalid client data\n");
            close(client_fd);
            continue;
        }

        // Send response to client
        char *message = "Hello, Client!";
        send(client_fd, message, strlen(message), 0);

        // Close connection
        close(client_fd);
    }

    return 0;
}

// Function to check if client IP is 127.0.0.1
void check_ip(struct sockaddr_in *cli, int len) {
    if (cli->sin_addr.s_addr == INADDR_ANY ||
            cli->sin_addr.s_addr == INADDR_LOOPBACK) {
        printf("Client IP is 127.0.0.1\n");
    } else {
        printf("Client IP is not 127.0.0.1\n");
    }
}

// Function to check if client TCP
void check_tcp(struct sockaddr_in *cli, int len) {
    if (cli->sin_family == AF_INET && cli->sin_port == htons(PORT)) {
        printf("Client is using TCP\n");
    } else {
        printf("Client is not using TCP\n");
    }
}

// Function to check if client UDP
void check_udp(struct sockaddr_in *cli, int len) {
    if (cli->sin_family == AF_INET && cli->sin_port == htons(PORT)) {
        printf("Client is using UDP\n");
    } else {
        printf("Client is not using UDP\n");
    }
}