//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

// Structure to hold client information
struct client_info {
    int sock;
    char ip_addr[INET_ADDRSTRLEN];
};

// Function to handle incoming connections
void handle_incoming_connection(int sock) {
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[256];

    // Receive the client's IP address and port number
    recvfrom(sock, buffer, 256, 0, (struct sockaddr *)&client_addr, &client_len);
    printf("Incoming connection from IP address: %s and port %d\n",
           inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    // Accept the connection and create a new socket
    int new_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    printf("Accepted connection on socket %d\n", new_sock);

    // Handle the new socket
    handle_client_data(new_sock);
}

// Function to handle client data
void handle_client_data(int sock) {
    char buffer[256];
    int bytes_recvd = recv(sock, buffer, 256, 0);
    printf("Received message from client: %s\n", buffer);

    // Send a response back to the client
    char *message = "Hello from the server!";
    send(sock, message, strlen(message), 0);
}

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    // Bind the socket to a specific port
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    // Accept and handle incoming connections
    while (1) {
        int client_sock = accept(sock, NULL, NULL);
        handle_incoming_connection(client_sock);
    }

    return 0;
}