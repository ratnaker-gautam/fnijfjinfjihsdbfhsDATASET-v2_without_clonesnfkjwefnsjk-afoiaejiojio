//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <errno.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_CONNECTIONS 10

void handleError(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

void createServerSocket(int *server_fd) {
    if ((*server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        handleError("Socket creation failed");
    }
}

void bindSocket(int server_fd, struct sockaddr_in *address) {
    if (bind(server_fd, (struct sockaddr *)address, sizeof(*address)) < 0) {
        handleError("Binding failed");
    }
}

void listenForConnections(int server_fd) {
    if (listen(server_fd, MAX_CONNECTIONS) < 0) {
        handleError("Listening failed");
    }
}

void acceptConnection(int server_fd, struct sockaddr_in *address, socklen_t *addr_len, int *new_socket) {
    if ((*new_socket = accept(server_fd, (struct sockaddr *)address, addr_len)) < 0) {
        handleError("Accepting connection failed");
    }
}

void echoMessage(int new_socket) {
    char buffer[BUFFER_SIZE] = {0};
    ssize_t received_bytes;

    if ((received_bytes = read(new_socket, buffer, BUFFER_SIZE)) < 0) {
        handleError("Read failed");
    }
    
    // Only echo if we got a valid message
    if (received_bytes > 0) {
        buffer[received_bytes] = '\0'; // Null-terminate the received string
        printf("Received: %s\n", buffer);
        
        if (write(new_socket, buffer, received_bytes) < 0) {
            handleError("Write failed");
        }
    }
}

void cleanup(int server_fd) {
    close(server_fd);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    socklen_t addr_len = sizeof(address);

    createServerSocket(&server_fd);

    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    bindSocket(server_fd, &address);
    listenForConnections(server_fd);
    
    printf("Server listening on port %d\n", PORT);

    while (1) {
        acceptConnection(server_fd, &address, &addr_len, &new_socket);
        printf("Connection accepted\n");
        
        echoMessage(new_socket);
        
        close(new_socket);
        printf("Connection closed\n");
    }

    cleanup(server_fd);
    return 0;
}