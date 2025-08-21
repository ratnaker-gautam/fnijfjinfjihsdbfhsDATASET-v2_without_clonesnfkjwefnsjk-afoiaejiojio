//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BUF_SIZE 1024

void *client_handler(void *socket_desc); // Function to handle clients

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1, addrlen = sizeof(address);

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }

    // Define the type of socket created
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY; // Accept incoming connections from any IP
    address.sin_port = htons(PORT); // Port number

    // Bind the socket to the defined address and port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }
    printf("Server is listening on port %d...\n", PORT);

    // The server will accept clients in an infinite loop.
    while(1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }
        printf("New connection accepted!\n");

        // Create a new thread for the client
        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, client_handler, (void *)&new_socket) < 0) {
            perror("Could not create thread");
            exit(EXIT_FAILURE);
        }
        printf("Handler assigned to client.\n");
    }

    // Close socket (this line will not be reached in this example)
    close(server_fd);
    return 0;
}

// Function to handle client communication
void *client_handler(void *socket_desc) {
    int sock = *(int *)socket_desc;
    char buffer[BUF_SIZE];
    int read_size;

    // Welcome message
    char *welcome_msg = "Welcome to the Chat Server!\nType 'exit' to quit.\n";
    send(sock, welcome_msg, strlen(welcome_msg), 0);

    // Handle incoming messages from client
    while ((read_size = recv(sock, buffer, BUF_SIZE, 0)) > 0) {
        buffer[read_size] = '\0'; // Null-terminate the buffer
        printf("Client: %s", buffer);

        // Check for exit command
        if (strcmp(buffer, "exit\n") == 0) {
            printf("Client disconnected.\n");
            break;
        }

        // Echo the received message back
        send(sock, buffer, read_size, 0);
    }

    // Clean and close the socket for this client
    close(sock);
    free(socket_desc);
    return 0;
}