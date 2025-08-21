//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define QUEUE_SIZE 10

void *handle_client(void *new_socket);
void error(const char *msg);

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    
    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0)
        error("socket failed");

    // Forcefully attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)))
        error("setsockopt");
    
    // Setting up the server address struct
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    
    // Bind the socket to the network address
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0)
        error("bind failed");

    // Start listening for incoming connections
    if (listen(server_fd, QUEUE_SIZE) < 0)
        error("listen");
    
    printf("Server is listening on port %d\n", PORT);

    while (1) {
        // Accept an incoming connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0)
            error("accept");

        printf("New connection established\n");

        // Create a new thread for each client connection
        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, handle_client, (void *)(intptr_t)new_socket) != 0)
            error("Thread creation failed");

        // Detach thread to allow it to run independently
        pthread_detach(thread_id);
    }

    close(server_fd);
    return 0;
}

void *handle_client(void *socket_desc) {
    int sock = (int)(intptr_t)socket_desc;
    char buffer[BUFFER_SIZE] = {0};
    int read_size;

    // Communicate with the client
    while ((read_size = recv(sock, buffer, BUFFER_SIZE, 0)) > 0) {
        // Echo back the received message
        send(sock, buffer, read_size, 0);
        memset(buffer, 0, BUFFER_SIZE); // Clear buffer after processing
    }

    if (read_size == 0) {
        printf("Client disconnected\n");
    } else if (read_size < 0) {
        perror("recv failed");
    }

    close(sock);
    return NULL;
}

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}