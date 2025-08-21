//GEMINI-pro DATASET v1.0 Category: Networking ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <errno.h>
#include <fcntl.h>

#define PORT 8080
#define MAX_CONNECTIONS 5
#define MAX_BUFFER_SIZE 1024

// Function declarations
int create_server();
int create_client(char *ip_address);
void handle_client(int client_socket);

int main(int argc, char *argv[]) {
    int server_socket, client_socket;
    int server_running = 1;

    // Create the server socket
    server_socket = create_server();
    if (server_socket == -1) {
        perror("create_server");
        exit(1);
    }

    // Start the server loop
    while (server_running) {
        // Wait for a client connection
        client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == -1) {
            perror("accept");
            continue;
        }
        // Handle the client connection in a separate thread
        pthread_t thread;
        pthread_create(&thread, NULL, (void *)handle_client, (void *)client_socket);
        pthread_detach(thread);
    }

    // Exit the server loop
    close(server_socket);
    return 0;
}

int create_server() {
    int server_socket;

    // Create a TCP socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        return -1;
    }

    // Set the socket to non-blocking mode
    fcntl(server_socket, F_SETFL, O_NONBLOCK);

    // Bind the socket to the localhost address and the specified port
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        close(server_socket);
        return -1;
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CONNECTIONS) == -1) {
        close(server_socket);
        return -1;
    }

    return server_socket;
}

int create_client(char *ip_address) {
    int client_socket;

    // Create a TCP socket
    client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket == -1) {
        return -1;
    }

    // Set the socket to non-blocking mode
    fcntl(client_socket, F_SETFL, O_NONBLOCK);

    // Connect to the server
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = inet_addr(ip_address);
    server_address.sin_port = htons(PORT);
    if (connect(client_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        if (errno != EINPROGRESS) {
            close(client_socket);
            return -1;
        }
    }

    return client_socket;
}

void handle_client(int client_socket) {
    int nread, nwritten;
    char buffer[MAX_BUFFER_SIZE];

    // Receive data from the client
    nread = recv(client_socket, buffer, MAX_BUFFER_SIZE, 0);
    if (nread == -1) {
        perror("recv");
        close(client_socket);
        return;
    }

    // Process the data
    // ...

    // Send data back to the client
    nwritten = send(client_socket, buffer, nread, 0);
    if (nwritten == -1) {
        perror("send");
        close(client_socket);
        return;
    }

    // Close the client socket
    close(client_socket);
}