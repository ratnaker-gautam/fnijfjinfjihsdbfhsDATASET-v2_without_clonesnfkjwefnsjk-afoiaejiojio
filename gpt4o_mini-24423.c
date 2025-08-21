//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <errno.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define BUFFER_SIZE 1024

void* handle_client(void* arg);
void error_handling(const char* msg);

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    pthread_t tid;

    // Create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        error_handling("Socket creation failed");
    }

    // Configure server address struct
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        error_handling("Binding failed");
    }

    // Listen for incoming connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        error_handling("Listening failed");
    }
    printf("Server listening on port %d\n", PORT);

    // Accept clients
    while (1) {
        if ((client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &addr_len)) < 0) {
            error_handling("Accepting client failed");
        }
        printf("Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Create a new thread for each client connection
        if (pthread_create(&tid, NULL, handle_client, (void*)&client_fd) != 0) {
            error_handling("Thread creation failed");
        }
        pthread_detach(tid); // Detach thread to clean up after it finishes
    }

    // Close the server socket (unreachable due to infinite loop)
    close(server_fd);
    return 0;
}

void* handle_client(void* arg) {
    int client_fd = *(int*)arg;
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Communicate with client
    while ((bytes_read = read(client_fd, buffer, sizeof(buffer))) > 0) {
        buffer[bytes_read] = '\0'; // null terminate string
        printf("Received from client: %s", buffer);
        
        // Echo back the message
        write(client_fd, buffer, bytes_read);
        printf("Echoed back to client.\n");
    }

    if (bytes_read < 0) {
        perror("Read error");
    } else {
        printf("Client disconnected.\n");
    }
    close(client_fd);
    return NULL;
}

void error_handling(const char* msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}