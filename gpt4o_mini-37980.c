//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_CLIENTS 10

void *client_handler(void *socket_desc);

int main() {
    int server_fd, new_socket, client_socket[MAX_CLIENTS];
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    pthread_t thread_id[MAX_CLIENTS];
    int client_count = 0;

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Forcefully attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Setsockopt failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port for the server
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Prepare to listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d\n", PORT);

    // Accept clients in a loop
    while (client_count < MAX_CLIENTS) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, 
                                  (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        printf("Client connected\n");

        // Store client socket in array
        client_socket[client_count] = new_socket;

        // Create a new thread for client
        if (pthread_create(&thread_id[client_count], NULL, client_handler, 
                           (void*)&client_socket[client_count]) < 0) {
            perror("Could not create thread");
            return 1;
        }

        client_count++;
    }

    // Close the socket
    close(server_fd);
    return 0;
}

void *client_handler(void *socket_desc) {
    int sock = *(int*)socket_desc;
    char buffer[BUFFER_SIZE] = {0};
    int valread;

    // Welcome message
    char *welcome_msg = "Welcome to the server! Type 'exit' to disconnect.\n";
    send(sock, welcome_msg, strlen(welcome_msg), 0);

    // Communicate with the client
    while ((valread = read(sock, buffer, BUFFER_SIZE)) > 0) {
        buffer[valread] = '\0';  // Null-terminate the received string

        if (strcmp(buffer, "exit\n") == 0) {
            printf("Client disconnected\n");
            break;
        }

        printf("Received: %s", buffer);
        send(sock, buffer, strlen(buffer), 0); // Echo back to client
    }

    // Close the socket
    close(sock);
    return 0;
}