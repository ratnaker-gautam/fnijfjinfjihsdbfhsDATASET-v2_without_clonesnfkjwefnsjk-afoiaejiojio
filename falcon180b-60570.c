//Falcon-180B DATASET v1.0 Category: Networking ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <sys/time.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define MAX_CLIENTS 100
#define BUFFER_SIZE 1024
#define SERVER_NAME "Claude Shannon"
#define SERVER_VERSION "1.0"

// Function to print error message and exit
void error(char *message) {
    perror(message);
    exit(1);
}

// Function to print welcome message
void welcome_message(int client_socket) {
    char welcome_msg[100];
    sprintf(welcome_msg, "Welcome to %s %s\r\n", SERVER_NAME, SERVER_VERSION);
    send(client_socket, welcome_msg, strlen(welcome_msg), 0);
}

// Function to handle client requests
void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_received;
    while ((bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0)) > 0) {
        // Echo the message back to the client
        send(client_socket, buffer, bytes_received, 0);
    }
    close(client_socket);
}

// Function to start the server
void start_server() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int opt = 1;
    int addrlen = sizeof(client_addr);

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error("socket failed");
    }

    // Set options on the socket
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        error("setsockopt");
    }

    // Bind the socket
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("bind failed");
    }

    // Listen for incoming connections
    if (listen(server_socket, BACKLOG) < 0) {
        error("listen");
    }

    while (TRUE) {
        // Accept a new connection
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen)) < 0) {
            error("accept");
        }

        // Print connection details
        printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Handle the client request
        handle_client(client_socket);
    }
}

int main() {
    start_server();
    return 0;
}