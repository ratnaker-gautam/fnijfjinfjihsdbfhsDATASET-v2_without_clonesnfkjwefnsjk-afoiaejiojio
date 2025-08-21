//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <signal.h>
#include <errno.h>

#define MAX_CLIENTS 10
#define MAX_BUFFER_SIZE 1024

// Global variables
int server_socket_fd;
int client_socket_fds[MAX_CLIENTS];
int num_clients = 0;
pthread_t client_threads[MAX_CLIENTS];

// Function prototypes
void handle_client(void *arg);
void cleanup(int signum);

int main() {
    // Create a server socket
    server_socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket_fd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(1234);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    // Bind the socket to the server address
    if (bind(server_socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket_fd, MAX_CLIENTS) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Register a signal handler for SIGINT (Ctrl+C)
    signal(SIGINT, cleanup);

    // Accept incoming connections and handle them in separate threads
    while (1) {
        // Accept a new connection
        int client_socket_fd = accept(server_socket_fd, NULL, NULL);
        if (client_socket_fd == -1) {
            perror("accept");
            continue;
        }

        // Create a new thread to handle the client
        pthread_t client_thread;
        pthread_create(&client_thread, NULL, (void *)handle_client, (void *)client_socket_fd);

        // Add the client socket file descriptor to the array of client socket file descriptors
        client_socket_fds[num_clients] = client_socket_fd;
        num_clients++;
    }

    // Close the server socket
    close(server_socket_fd);
    return 0;
}

void handle_client(void *arg) {
    int client_socket_fd = (int)arg;

    // Receive data from the client
    char buffer[MAX_BUFFER_SIZE];
    int bytes_received = recv(client_socket_fd, buffer, MAX_BUFFER_SIZE, 0);
    if (bytes_received == -1) {
        perror("recv");
        close(client_socket_fd);
        return;
    }

    // Process the data
    // ...

    // Send data back to the client
    if (send(client_socket_fd, buffer, bytes_received, 0) == -1) {
        perror("send");
        close(client_socket_fd);
        return;
    }

    // Close the client socket
    close(client_socket_fd);
}

void cleanup(int signum) {
    // Close all client sockets
    for (int i = 0; i < num_clients; i++) {
        close(client_socket_fds[i]);
    }

    // Close the server socket
    close(server_socket_fd);

    // Exit the program
    exit(EXIT_SUCCESS);
}