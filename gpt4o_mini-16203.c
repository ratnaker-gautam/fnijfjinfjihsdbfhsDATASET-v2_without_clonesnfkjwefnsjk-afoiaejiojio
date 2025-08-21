//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <errno.h>

#define PORT 8080
#define BACKLOG 10
#define MAX_CLIENTS 100
#define IP_SIZE 16

const char *blacklist[] = {
    "192.168.1.10",
    "192.168.1.20",
    NULL
};

// Function to check if an IP is in the blacklist
int is_ip_blacklisted(const char *ip) {
    for (int i = 0; blacklist[i] != NULL; i++) {
        if (strcmp(ip, blacklist[i]) == 0) {
            return 1; // IP is blacklisted
        }
    }
    return 0; // IP is allowed
}

// Function to handle client connections
void handle_client(int client_socket, struct sockaddr_in client_addr) {
    char client_ip[IP_SIZE];
    inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, sizeof(client_ip));

    printf("Connection attempt from %s\n", client_ip);
    
    if (is_ip_blacklisted(client_ip)) {
        printf("Connection from %s denied: IP is blacklisted.\n", client_ip);
        close(client_socket); // Close the connection
        return;
    }

    // Connection allowed, send a welcome message
    const char *welcome_msg = "Welcome to the server!\n";
    send(client_socket, welcome_msg, strlen(welcome_msg), 0);
    printf("Connection from %s accepted.\n", client_ip);

    // Close client connection after sending the message
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create the socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Zero out the server address structure
    memset(&server_addr, 0, sizeof(server_addr));

    // Set up the server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Listen on any interface
    server_addr.sin_port = htons(PORT); // Port to listen on

    // Bind the socket to the specified IP and port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    } 

    // Start listening for connections
    if (listen(server_socket, BACKLOG) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        // Accept a connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue; // Try to accept the next connection
        }

        // Handle the client connection
        handle_client(client_socket, client_addr);
    }

    // Close the server socket (Not reachable in this implementation)
    close(server_socket);
    return 0;
}