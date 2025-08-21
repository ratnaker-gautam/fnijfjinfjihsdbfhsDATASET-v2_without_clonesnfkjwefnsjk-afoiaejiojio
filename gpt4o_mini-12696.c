//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

// Function to create and set up a server socket
int setup_server_socket() {
    int server_fd;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Binding failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 3) < 0) {
        perror("Listening failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    return server_fd;
}

// Echo data received from the client
void echo_data(int new_socket) {
    char buffer[BUFFER_SIZE] = {0};
    int bytes_read;

    while ((bytes_read = read(new_socket, buffer, BUFFER_SIZE)) > 0) {
        printf("Server received: %s", buffer);
        send(new_socket, buffer, bytes_read, 0);
        memset(buffer, 0, BUFFER_SIZE); // Clear the buffer
    }

    if (bytes_read < 0) {
        perror("Read error");
    }

    close(new_socket);
}

// Client function to connect and send data
void run_client(const char *message) {
    int sock = 0;
    struct sockaddr_in serv_addr;

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation error");
        return;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        perror("Invalid address");
        return;
    }

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Connection to server failed");
        return;
    }

    send(sock, message, strlen(message), 0);
    printf("Client sent: %s\n", message);
    char buffer[BUFFER_SIZE] = {0};
    read(sock, buffer, BUFFER_SIZE);
    printf("Client received: %s\n", buffer);
    
    close(sock);
}

// Main function orchestrating the server/client operations
int main() {
    if (fork() == 0) {
        // Child process to run server
        int server_fd = setup_server_socket();
        struct sockaddr_in address;
        int addrlen = sizeof(address);

        while (1) {
            int new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);
            if (new_socket < 0) {
                perror("Accept failed");
                continue;
            }
            echo_data(new_socket);
        }

        close(server_fd);
    } else {
        // Parent process to run client after a brief sleep
        sleep(1); // Give the server time to start
        run_client("Hello, Turing!");
    }

    return 0;
}