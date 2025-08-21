//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <signal.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define BUF_SIZE 1024

void handle_client(int client_socket);
void sigchld_handler(int s);

int main() {
    int server_fd, client_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // 1. Set up signal handler to clean up zombie processes
    signal(SIGCHLD, sigchld_handler);

    // 2. Create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // 3. Setting options for socket
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // 4. Define server address
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // 5. Bind the socket to the address
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // 6. Listen for incoming connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        // 7. Accept a new client
        if ((client_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            continue;
        }

        printf("New connection accepted\n");

        // 8. Fork process to handle client
        if (fork() == 0) {
            close(server_fd); // Close server socket in child
            handle_client(client_socket);
            close(client_socket);
            exit(0);
        }
        close(client_socket); // Close client socket in parent
    }

    close(server_fd); // Clean up server socket
    return 0;
}

void handle_client(int client_socket) {
    char buffer[BUF_SIZE];
    int bytes_read;

    // 9. Communicate with the client
    while ((bytes_read = read(client_socket, buffer, BUF_SIZE)) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate the string
        printf("Client: %s\n", buffer);
        // 10. Echo back the message
        send(client_socket, buffer, bytes_read, 0);
    }

    if (bytes_read == 0) {
        printf("Client disconnected\n");
    } else {
        perror("Read failed");
    }
}

void sigchld_handler(int s) {
    // Reap all dead processes
    while(waitpid(-1, NULL, WNOHANG) > 0);
}